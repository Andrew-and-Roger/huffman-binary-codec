#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <queue>
#include <bitset>
#include <vector>
#include <windows.h>

using namespace std;

// узел дерева
struct Node {
    string s;
    int n;
    Node *l, *r;
    Node(string v, int c) : s(v), n(c), l(0), r(0) {}
};

// сравнение для очереди
struct Cmp {
    bool operator()(Node* a, Node* b) { return a->n > b->n; }
};

// строим дерево хаффмана
Node* buildTree(map<string,int>& f) {
    priority_queue<Node*, vector<Node*>, Cmp> q;
    for (auto& p : f) q.push(new Node(p.first, p.second));
    while (q.size() > 1) {
        Node* a = q.top(); q.pop();
        Node* b = q.top(); q.pop();
        Node* p = new Node("", a->n + b->n);
        p->l = a; p->r = b;
        q.push(p);
    }
    return q.empty() ? 0 : q.top();
}

// получаем коды
void makeCodes(Node* t, string c, map<string,string>& tab) {
    if (!t) return;
    if (!t->s.empty()) tab[t->s] = c;
    makeCodes(t->l, c + "0", tab);
    makeCodes(t->r, c + "1", tab);
}

// вывод дерева
void showTree(Node* t, string p = "") {
    if (!t) return;
    if (!t->s.empty())
        cout << "вход: " << t->s << " | код: " << p << " | частота: " << t->n << endl;
    showTree(t->l, p + "0");
    showTree(t->r, p + "1");
}

// чистим память
void delTree(Node* t) {
    if (t) { delTree(t->l); delTree(t->r); delete t; }
}

int main() {
    // русский в консоли (utf-8)
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    setlocale(LC_ALL, "ru_RU.UTF-8");

    int len;
    cout << "длина кодового слова: ";
    cin >> len;
    cout << endl;

    // читаем файл
    ifstream in("C:\\theory_of_info\\lab2\\input.txt", ios::binary);
    if (!in) { cerr << "не открыт input.txt" << endl; return 1; }

    string text, bits;
    char ch;
    while (in.get(ch)) {
        text += ch;
        bits += bitset<8>(ch).to_string();
    }
    in.close();

    // режем на куски
    vector<string> parts;
    for (size_t i = 0; i < bits.size(); i += len)
        parts.push_back(bits.substr(i, len));

    // считаем частоты
    map<string,int> freq;
    for (auto& p : parts) freq[p]++;

    // дерево и коды
    Node* root = buildTree(freq);
    if (!root) { cerr << "дерево не построено" << endl; return 1; }

    map<string,string> code;
    makeCodes(root, "", code);

    // кодируем
    string enc;
    for (auto& p : parts) enc += code[p];

    // пишем в файл
    ofstream out("C:\\theory_of_info\\lab2\\encoded.bin", ios::binary);
    if (!out) { cerr << "не создан encoded.bin" << endl; delTree(root); return 1; }

    for (size_t i = 0; i < enc.size(); i += 8) {
        string b = enc.substr(i, 8);
        while (b.size() < 8) b += '0';
        char c = (char)bitset<8>(b).to_ulong();
        out.write(&c, 1);
    }
    out.close();

    // вывод
    cout << "исходный текст:\n" << text << endl << endl;
    cout << "биты:\n" << bits << endl << endl;
    cout << "закодировано:\n" << enc << endl << endl;

    cout << "дерево:\n";
    showTree(root);
    cout << endl;

    cout << "словарь:\n";
    for (auto& p : code) cout << p.first << " -> " << p.second << endl;
    cout << endl;

    // расчёт сжатия
    int total = 0;
    cout << "расчёт:\n";
    for (auto& p : freq) {
        int cl = code[p.first].size();
        cout << "кусок: " << p.first << " | частота: " << p.second
             << " | длина: " << cl << " | вклад: " << p.second * cl << endl;
        total += p.second * cl;
    }

    int bytes = (total + 7) / 8;
    int orig = text.size();

    cout << "\nвсего бит: " << total << endl;
    cout << "всего байт: " << bytes << endl;
    cout << "исходный размер: " << orig << " байт" << endl;
    cout << "после сжатия: " << bytes << " байт" << endl;
    cout << "коэффициент: " << (double)bytes / orig << endl;

    delTree(root);
    return 0;
}
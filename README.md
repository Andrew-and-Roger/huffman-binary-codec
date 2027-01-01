# Huffman Binary Codec (C++)

Laboratory work on coding theory (IATE NRNU MEPhI).

The program reads a text file, converts it to a bit string, splits it into fixed-length segments, builds a Huffman tree based on segment frequencies, encodes the data, writes it to a binary file, and calculates the compression ratio.

## How it works

1. Read text file and convert each character to 8-bit binary.
2. Split the bit string into segments of length `n`.
3. Count segment frequencies.
4. Build a Huffman tree and generate codes.
5. Encode all segments and write bits to `encoded.bin`.
6. Print the tree, code table, and compression stats.

## Example

Input `input.txt`:

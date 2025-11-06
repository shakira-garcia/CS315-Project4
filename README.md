Project 4 — Huffman Decoder 
Student Information

Name: Shakira Garcia
Student ID: 008218438
Repository Link: https://github.com/shakira-garcia/CS315-Project4.git

Collaboration & Sources

This project is my own work except for the provided starter utilities (from Project 3) and places I clearly note outside help.

Starter utilities: utils.hpp/.cpp (error/IO helpers), and the Blue testing scripts/paths provided by the instructor.

AI use (ChatGPT): I used ChatGPT to help with make my comments more understandable, to outline the overview project. 
-Also, when testing blue to make sure I don't put my project in a different directory.

Sources (what I used each for)

Smart pointers & safe node creation

unique_ptr ownership model for tree nodes: https://www.geeksforgeeks.org/unique_ptr-in-cpp/

std::make_unique usage: https://www.geeksforgeeks.org/stdmake_unique-in-cpp-14/

Core STL types used by the decoder

std::vector as the container for (word, code) pairs from the header: https://www.geeksforgeeks.org/vector-in-cpp-stl/

std::vector::push_back when assembling lists/lines: https://www.geeksforgeeks.org/stdvectorpush_back-in-cpp/

std::pair to store (word, code) entries: https://www.geeksforgeeks.org/pair-in-cpp-stl/

std::string basics: https://www.geeksforgeeks.org/cpp-strings/

File & stream handling

std::getline to read header lines reliably: https://www.geeksforgeeks.org/getline-string-cpp/

File I/O patterns (ifstream/ofstream): https://www.geeksforgeeks.org/file-handling-c-classes/

std::ios::trunc when creating output file: https://www.geeksforgeeks.org/ios-trunc-in-cpp/

Basic I/O refresher (<<, >>, stream states): https://www.geeksforgeeks.org/basic-input-output-c/

Meaning of EOF for decode loop termination: https://www.geeksforgeeks.org/what-is-the-meaning-of-eof-in-c/

Algorithms / helpers

std::sort when I needed deterministic ordering of any vectors I emit: https://www.geeksforgeeks.org/sort-c-stl/

std::isspace to ignore whitespace (newlines) in the .code stream: https://www.geeksforgeeks.org/isspace-function-in-c-c-with-examples/

Implementation Details
Overview

Project 4 decodes a message using only the header (.hdr) and code (.code) files produced by Project 3.

Input: <base>.hdr and <base>.code under input_output/.

Output: <base>.tokens_decoded (one token per line) under input_output/.

Goal: Reconstruct the exact token sequence that the encoder originally produced in <base>.tokens.

Decoder module (HuffmanDecoder)

Read header → vector of pairs
Load each line of <base>.hdr with getline. Split into (word, code) and store in std::vector<std::pair<std::string,std::string>>.

Build tree from header
Start from an empty root. For each (word, code):

Walk the code’s bits from the root ('0' → left, '1' → right), creating child nodes as needed.

The final node becomes a leaf labeled with word.
Special case: a single-word header (tree of height 0) is handled (leaf at root).

Decode the .code stream
Read characters from <base>.code one by one:

Ignore whitespace (isspace).

'0' → go left, '1' → go right.

Upon reaching a leaf: write leaf->word followed by newline to <base>.tokens_decoded, then reset to root and continue.

Determinism
Tree reconstruction is deterministic from the header mapping; decoding is purely driven by the code stream.

Error Handling & Edge Cases

CLI usage: program expects exactly two arguments: <file>.hdr <file>.code.

File existence: use utils checks (readable header, readable code, writable output).

Sanity checks:

Header lines must start with a word (not 0/1), and each code consists only of 0/1.

Code file should contain only 0/1 and whitespace; unknown characters cause a friendly error.

Incomplete code stream: if input ends while at an internal node (not a leaf), print an error and exit gracefully.

Single-word trees: if the header contains only one (word, code) (or empty code), treat the root as the leaf and write that word once per codeword encountered.

Testing & Status
What works

Rebuilds the Huffman tree from <base>.hdr.

Decodes <base>.code into input_output/<base>.tokens_decoded (one token per line).

Ignores whitespace in .code (newlines are expected).

Handles single-token trees and malformed lines with clear messages.

Testing & Status
What works

Rebuilds the Huffman tree from <base>.hdr.

Decodes <base>.code into input_output/<base>.tokens_decoded (one token per line).

Ignores whitespace in .code (newlines are expected).

Handles single-token trees and malformed lines with clear messages.

Build / Run (local)
g++ -std=c++20 -Wall *.cpp -o huffman_decoder.x
./huffman_decoder.x input_output/article.hdr input_output/article.code
# Produces: input_output/article.tokens_decoded


To verify against the original tokens from encoding (if you have them):

diff -u input_output/article.tokens_decoded input_output/article.tokens
# no output from diff == match

Testing on Blue

One-time setup in your project directory

cp /home/faculty/kooshesh/cs315_fall2025/project4/copy_files.bash .
cp /home/faculty/kooshesh/cs315_fall2025/project4/compile_and_test_project4.bash .


Copy sample inputs

bash copy_files.bash
# places sample .hdr/.code into input_output/


Compile, run, compare (runs across all pairs in input_output/)

bash compile_and_test_project4.bash
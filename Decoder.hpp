
#ifndef PROJECT4_DECODER_HPP
#define PROJECT4_DECODER_HPP

#include <string>
#include <memory>
#include <vector>
#include <utility>
#include <istream>
#include <ostream>

class HuffmanDecoder {
public:
    HuffmanDecoder() = default;

    // Build the Huffman tree from (word, code) pairs read from the .hdr
    bool buildFromHeader(const std::vector<std::pair<std::string, std::string>>& headerPairs);

    // Decode a stream of '0'/'1' (ignore whitespace) and write one word per line
    bool decode(std::istream& in, std::ostream& out) const;

private:
    struct Node {
        std::string word;                 // non-empty only on leaves
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;
        bool isLeaf() const { return !left && !right; }
    };

    std::unique_ptr<Node> root_ = std::make_unique<Node>();

    // Insert a (word, code) into the tree; returns false on malformed input
    bool insertPath(const std::string& word, const std::string& code);
};

#endif // PROJECT4_DECODER_HPP


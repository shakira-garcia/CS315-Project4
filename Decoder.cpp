#include "Decoder.hpp"

#include <cctype>
#include <algorithm>
#include <string>

// Insert a single (word, code) path into the tree
bool HuffmanDecoder::insertPath(const std::string& word, const std::string& code) {
    Node* cur = root_.get();

    // Single-word special case (empty code means the root is the only leaf)
    if (code.empty()) {
        if (!cur->word.empty() || cur->left || cur->right) return false;
        cur->word = word;
        return true;
    }

    // Walk all but the last bit, creating interior nodes as needed
    for (std::size_t i = 0; i + 1 < code.size(); ++i) {
        char b = code[i];
        if (b == '0') {
            if (!cur->left) cur->left = std::make_unique<Node>();
            cur = cur->left.get();
        } else if (b == '1') {
            if (!cur->right) cur->right = std::make_unique<Node>();
            cur = cur->right.get();
        } else {
            return false; // invalid char
        }
        if (!cur->word.empty()) return false; // interior node cannot already be a leaf
    }

    // Attach the leaf at the last bit
    char last = code.back();
    std::unique_ptr<Node>* slot = nullptr;  // <-- FIX: pointer to unique_ptr
    if (last == '0') {
        if (!cur->left) cur->left = std::make_unique<Node>();
        slot = &cur->left;
    } else if (last == '1') {
        if (!cur->right) cur->right = std::make_unique<Node>();
        slot = &cur->right;
    } else {
        return false;
    }

    Node* leaf = slot->get();                // OK: slot points to a unique_ptr<Node>
    if (!leaf->isLeaf() || !leaf->word.empty()) return false;
    leaf->word = word;
    return true;
}

bool HuffmanDecoder::buildFromHeader(const std::vector<std::pair<std::string, std::string>>& headerPairs) {
    root_ = std::make_unique<Node>();
    if (headerPairs.empty()) return true;

    // Degenerate 1-word case: permit empty code or "0"
    if (headerPairs.size() == 1) {
        const auto& p = headerPairs.front();
        if (p.second.empty() || p.second == "0") {
            root_->word = p.first;
            return true;
        }
        // otherwise, fall through and insert normally
    }

    for (const auto& kv : headerPairs) {
        const std::string& word = kv.first;
        const std::string& code = kv.second;

        for (char c : code) {
            if (c != '0' && c != '1') return false;
        }
        if (!insertPath(word, code)) return false;
    }
    return true;
}

bool HuffmanDecoder::decode(std::istream& in, std::ostream& out) const {
    const Node* cur = root_.get();

    int ch;
    while ((ch = in.get()) != std::char_traits<char>::eof()) {
        if (ch == '0') {
            if (!cur->left) return false;
            cur = cur->left.get();
        } else if (ch == '1') {
            if (!cur->right) return false;
            cur = cur->right.get();
        } else if (ch == '\n' || ch == '\r' || ch == ' ' || ch == '\t') {
            continue; // ignore whitespace in .code
        } else {
            return false; // unexpected character
        }

        if (cur->isLeaf()) {
            if (cur->word.empty()) return false; // malformed tree
            out << cur->word << '\n';
            cur = root_.get();
        }
    }

    // Must end cleanly at the root (not mid-code)
    return cur == root_.get();
}




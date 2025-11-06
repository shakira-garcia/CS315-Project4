#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>
#include <vector>
#include <utility>

#include "Decoder.hpp"
#include "utils.hpp"

// Read "<word> <code>" per line.
static bool readHeader(const std::filesystem::path& hdrPath,
                       std::vector<std::pair<std::string,std::string>>& outPairs)
{
    std::ifstream in(hdrPath);
    if (!in.is_open()) return false;
    outPairs.clear();
    std::string word, code;
    while (in >> word >> code) {
        outPairs.emplace_back(word, code);
    }
    if (!in.eof()) return false; // odd token count => malformed
    return true;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <hdr-filename> <code-filename>\n";
        return 1;
    }

    const std::string dirName = "input_output";
    std::filesystem::path hdrPath  = std::filesystem::path(dirName) / std::filesystem::path(argv[1]).filename();
    std::filesystem::path codePath = std::filesystem::path(dirName) / std::filesystem::path(argv[2]).filename();

    // Output name is based on the .code file's base.
    const std::string outBase = std::filesystem::path(codePath).stem().string();
    std::filesystem::path outPath = std::filesystem::path(dirName) / (outBase + ".tokens_decoded");

    // I/O checks using your utils:
    if (error_type s; (s = directoryExists(dirName)) != NO_ERROR)            exitOnError(s, dirName);
    if (error_type s; (s = regularFileExistsAndIsAvailable(hdrPath.string())) != NO_ERROR)
        exitOnError(s, hdrPath.string());
    if (error_type s; (s = regularFileExistsAndIsAvailable(codePath.string())) != NO_ERROR)
        exitOnError(s, codePath.string());
    if (error_type s; (s = canOpenForWriting(outPath.string())) != NO_ERROR) exitOnError(s, outPath.string());

    // Minimal “shape” checks the assignment suggested:
    {
        std::ifstream in(hdrPath);
        std::string firstWord;
        if (in >> firstWord) {
            if (!firstWord.empty() && (firstWord[0] == '0' || firstWord[0] == '1')) {
                std::cerr << "Error: header file looks invalid (starts with a code).\n";
                return 1;
            }
        }
    }
    {
        std::ifstream in(codePath);
        int c = in.peek();
        if (c != '0' && c != '1' && c != '\n' && c != '\r' && c != ' ' && c != '\t') {
            std::cerr << "Error: code file does not appear to start with 0/1 or whitespace.\n";
            return 1;
        }
    }

    // Build decoder and run.
    std::vector<std::pair<std::string,std::string>> headerPairs;
    if (!readHeader(hdrPath, headerPairs)) {
        std::cerr << "Error: malformed header file '" << hdrPath.string() << "'.\n";
        return 1;
    }

    HuffmanDecoder decoder;
    if (!decoder.buildFromHeader(headerPairs)) {
        std::cerr << "Error: could not reconstruct Huffman tree from header.\n";
        return 1;
    }

    std::ifstream codeIn(codePath);
    std::ofstream out(outPath, std::ios::out | std::ios::trunc);
    if (!codeIn.is_open() || !out.is_open()) {
        std::cerr << "Error: unable to open input/output during decode.\n";
        return 1;
    }
    if (!decoder.decode(codeIn, out)) {
        std::cerr << "Error: code stream ended unexpectedly (truncated or malformed).\n";
        return 1;
    }

    return 0;
}

#include "../include/HuffmanCodec.h"
#include "../include/MinHeap.h"
#include "../include/StudentList.h"
#include <iostream>
#include <iomanip>

namespace {

struct CodeRow {
    unsigned char ch;
    int freq;
    std::string code;
};

struct CodeRowFreqDesc {
    bool operator()(const CodeRow& a, const CodeRow& b) const {
        if (a.freq != b.freq) return a.freq > b.freq;
        return a.ch < b.ch;
    }
};

std::string formatPrintableChar(unsigned char c) {
    if (c == ' ')  return "' ' (sp)";
    if (c == '\n') return "'\\n'";
    if (c == '\t') return "'\\t'";
    if (c == '\r') return "'\\r'";
    if (c >= 33 && c <= 126) {
        std::string s = "'";
        s += static_cast<char>(c);
        s += "'";
        return s;
    }
    return "0x" + std::to_string(static_cast<int>(c));
}

} // namespace

HuffmanCodec::HuffmanCodec()
    : root(nullptr), packedBuffer(nullptr), packedLen(0), validBitCount(0) {
    for (int i = 0; i < 256; ++i) {
        freqTable[i] = 0;
        codeTable[i].clear();
    }
}

HuffmanCodec::~HuffmanCodec() {
    clear();
}

void HuffmanCodec::destroyTree(HuffNode* node) {
    if (!node) return;
    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}

void HuffmanCodec::clear() {
    destroyTree(root);
    root = nullptr;
    delete[] packedBuffer;
    packedBuffer = nullptr;
    packedLen = 0;
    validBitCount = 0;
    for (int i = 0; i < 256; ++i) {
        freqTable[i] = 0;
        codeTable[i].clear();
    }
}

void HuffmanCodec::buildCodesRec(const HuffNode* node, const std::string& prefix) {
    if (!node) return;
    if (node->isLeaf) {
        codeTable[node->ch] = prefix.empty() ? "0" : prefix;
        return;
    }
    buildCodesRec(node->left, prefix + "0");
    buildCodesRec(node->right, prefix + "1");
}

void HuffmanCodec::packBits(const std::string& bits) {
    delete[] packedBuffer;
    validBitCount = static_cast<int>(bits.size());
    packedLen = (validBitCount + 7) / 8;
    if (packedLen == 0) {
        packedBuffer = nullptr;
        return;
    }
    packedBuffer = new uint8_t[packedLen];
    for (int i = 0; i < packedLen; ++i) packedBuffer[i] = 0;

    for (int i = 0; i < validBitCount; ++i) {
        if (bits[i] == '1') {
            packedBuffer[i / 8] |= static_cast<uint8_t>(1u << (7 - (i % 8)));
        }
    }
}

CompressionStats HuffmanCodec::compressAndVerify(const std::string& text) {
    clear();
    CompressionStats st;
    st.charCount = static_cast<int>(text.size());
    st.originalBits = st.charCount * 8;

    if (text.empty()) {
        st.losslessVerified = true;
        return st;
    }

    for (size_t i = 0; i < text.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(text[i]);
        ++freqTable[c];
    }

    MinHeap<HuffNode*, NodePtrLess> pq(64);
    int orderCounter = 0;
    for (int c = 0; c < 256; ++c) {
        if (freqTable[c] > 0) {
            ++st.uniqueChars;
            pq.insert(new HuffNode(static_cast<unsigned char>(c), freqTable[c], true, orderCounter++));
        }
    }

    if (pq.size() == 1) {
        // Single unique symbol edge case: attach under a dummy root so '0' decodes cleanly
        HuffNode* only = nullptr;
        pq.extractMin(only);
        root = new HuffNode(0, only->freq, false, orderCounter++, only, nullptr);
    } else {
        while (pq.size() > 1) {
            HuffNode* a = nullptr;
            HuffNode* b = nullptr;
            pq.extractMin(a);
            pq.extractMin(b);
            HuffNode* parent = new HuffNode(0, a->freq + b->freq, false, orderCounter++, a, b);
            pq.insert(parent);
        }
        pq.extractMin(root);
    }

    buildCodesRec(root, "");

    st.encodedBits.reserve(text.size() * 5);
    for (size_t i = 0; i < text.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(text[i]);
        st.encodedBits += codeTable[c];
    }

    packBits(st.encodedBits);

    st.compressedBits = static_cast<int>(st.encodedBits.size());
    st.packedBytes = packedLen;
    st.compressionRatio = static_cast<double>(st.compressedBits) / static_cast<double>(st.originalBits);
    st.spaceSavingsPct = (1.0 - st.compressionRatio) * 100.0;
    st.avgBitsPerChar = static_cast<double>(st.compressedBits) / static_cast<double>(st.charCount);

    st.decodedText = decompressPacked();
    st.losslessVerified = (st.decodedText == text);
    return st;
}

std::string HuffmanCodec::decompress(const std::string& bitStream) const {
    if (!root || bitStream.empty()) return "";

    std::string out;
    const HuffNode* curr = root;
    for (size_t i = 0; i < bitStream.size(); ++i) {
        curr = (bitStream[i] == '0') ? curr->left : curr->right;
        if (!curr) break;
        if (curr->isLeaf) {
            out += static_cast<char>(curr->ch);
            curr = root;
        }
    }
    return out;
}

std::string HuffmanCodec::decompressPacked() const {
    if (!root || validBitCount == 0 || !packedBuffer) return "";

    std::string out;
    const HuffNode* curr = root;
    for (int i = 0; i < validBitCount; ++i) {
        bool bitOne = (packedBuffer[i / 8] & static_cast<uint8_t>(1u << (7 - (i % 8)))) != 0;
        curr = bitOne ? curr->right : curr->left;
        if (!curr) break;
        if (curr->isLeaf) {
            out += static_cast<char>(curr->ch);
            curr = root;
        }
    }
    return out;
}

void HuffmanCodec::printCodeTable(int limit) const {
    CodeRow rows[256];
    int n = 0;
    for (int c = 0; c < 256; ++c) {
        if (freqTable[c] > 0) {
            rows[n].ch = static_cast<unsigned char>(c);
            rows[n].freq = freqTable[c];
            rows[n].code = codeTable[c];
            ++n;
        }
    }
    if (n == 0) {
        std::cout << "  [no Huffman tree built yet]\n";
        return;
    }

    SortStats dummy;
    Sorter<CodeRow, CodeRowFreqDesc>::run(rows, n, ALG_MERGE, CodeRowFreqDesc(), dummy);

    std::cout << "  " << std::left << std::setw(12) << "Character"
              << std::right << std::setw(8) << "Freq"
              << std::setw(8) << "Bits"
              << "   " << std::left << "Prefix Code\n";

    int show = (limit > 0 && limit < n) ? limit : n;
    for (int i = 0; i < show; ++i) {
        std::cout << "  " << std::left << std::setw(12) << formatPrintableChar(rows[i].ch)
                  << std::right << std::setw(8) << rows[i].freq
                  << std::setw(8) << rows[i].code.size()
                  << "   " << std::left << rows[i].code << "\n";
    }
    if (show < n) {
        std::cout << "  (" << (n - show) << " lower-frequency symbols not shown, "
                  << n << " unique symbols total)\n";
    }
}

void HuffmanCodec::printSummary(const CompressionStats& st) const {
    std::cout << "  Characters processed : " << st.charCount
              << " (" << st.uniqueChars << " distinct ASCII symbols)\n";
    std::cout << "  Original size (8b/c) : " << st.originalBits << " bits ("
              << st.charCount << " bytes)\n";
    std::cout << "  Compressed payload   : " << st.compressedBits << " bits ("
              << st.packedBytes << " packed bytes, "
              << std::fixed << std::setprecision(2) << st.avgBitsPerChar << " bits/char)\n";
    std::cout << "  Compression ratio    : " << std::fixed << std::setprecision(3)
              << st.compressionRatio << " (" << std::setprecision(1)
              << st.spaceSavingsPct << "% space saved)\n";
    std::cout << "  Lossless round-trip  : "
              << (st.losslessVerified ? "VERIFIED (decoded output == original byte-for-byte)"
                                      : "MISMATCH")
              << "\n";
}

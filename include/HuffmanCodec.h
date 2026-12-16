#ifndef HUFFMAN_CODEC_H
#define HUFFMAN_CODEC_H

#include <string>
#include <cstdint>

/*
 * Module M6: HuffmanCodec (Prefix-free variable-length text compressor using binary tree + MinHeap)
 *
 * Operations:
 *   compress(text, summaryOut)   - Builds frequency table & Huffman tree, encodes bits.
 *                                  Time: O(N + K log K) where N = text length, K <= 256 unique chars
 *   decompress(bitStream)        - Walks Huffman tree root-to-leaf to recover plaintext.
 *                                  Time: O(B) where B = total encoded bits
 *   printCodeTable(maxRows)      - Prints characters sorted by frequency with prefix codes.
 *                                  Time: O(K log K)
 *   clear()                      - Frees Huffman tree nodes and packed byte buffer.
 *                                  Time: O(K)
 */

struct CompressionStats {
    int charCount;
    int uniqueChars;
    int originalBits;
    int compressedBits;
    int packedBytes;
    double compressionRatio; // compressedBits / originalBits (e.g. 0.562)
    double spaceSavingsPct;  // (1 - ratio) * 100
    double avgBitsPerChar;
    bool losslessVerified;
    std::string encodedBits;
    std::string decodedText;

    CompressionStats()
        : charCount(0),
          uniqueChars(0),
          originalBits(0),
          compressedBits(0),
          packedBytes(0),
          compressionRatio(0.0),
          spaceSavingsPct(0.0),
          avgBitsPerChar(0.0),
          losslessVerified(false) {}
};

class HuffmanCodec {
private:
    struct HuffNode {
        unsigned char ch;
        int freq;
        bool isLeaf;
        int tieOrder;
        HuffNode* left;
        HuffNode* right;

        HuffNode(unsigned char c, int f, bool leaf, int ord,
                 HuffNode* l = nullptr, HuffNode* r = nullptr)
            : ch(c), freq(f), isLeaf(leaf), tieOrder(ord), left(l), right(r) {}
    };

    struct NodePtrLess {
        bool operator()(const HuffNode* a, const HuffNode* b) const {
            if (a->freq != b->freq) return a->freq < b->freq;
            return a->tieOrder < b->tieOrder;
        }
    };

    HuffNode* root;
    int freqTable[256];
    std::string codeTable[256];
    uint8_t* packedBuffer;
    int packedLen;
    int validBitCount;

    HuffmanCodec(const HuffmanCodec&) = delete;
    HuffmanCodec& operator=(const HuffmanCodec&) = delete;

    void destroyTree(HuffNode* node);
    void buildCodesRec(const HuffNode* node, const std::string& prefix);
    void packBits(const std::string& bits);

public:
    HuffmanCodec();
    ~HuffmanCodec();

    CompressionStats compressAndVerify(const std::string& text);
    std::string decompress(const std::string& bitStream) const;
    std::string decompressPacked() const;

    void printCodeTable(int limit = 15) const;
    void printSummary(const CompressionStats& st) const;
    void clear();
};

#endif

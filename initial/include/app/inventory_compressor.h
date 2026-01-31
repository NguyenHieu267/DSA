#ifndef INVENTORY_COMPRESSOR_H
#define INVENTORY_COMPRESSOR_H

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <utility>
#include "inventory.h"
#include "hash/xMap.h"
#include "heap/Heap.h"
#include "list/XArrayList.h"

inline int hashChar(char& key, int capacity) {
    return (int)key % capacity;
}

inline bool charEqual(char& lhs, char& rhs) {
    return lhs == rhs;
}

inline bool stringEqual(std::string& lhs, std::string& rhs) {
    return lhs == rhs;
}

inline bool intValueEqual(int& lhs, int& rhs) {
    return lhs == rhs;
}

template<int treeOrder>
class HuffmanTree {
public:
    struct HuffmanNode {
        char symbol;
        int freq;
        int order;
        XArrayList<HuffmanNode*> children;

        HuffmanNode(char s, int f) : symbol(s), freq(f), children() {}; //Leaf node
        HuffmanNode(int f, const  XArrayList<HuffmanNode*>& childs) : symbol('\0'), freq(f), children(childs) {}; //Internal node
    };

    HuffmanTree();
    ~HuffmanTree();

    void build(XArrayList<pair<char, int>>& symbolsFreqs);
    void generateCodes(xMap<char, std::string>& table);
    std::string decode(const std::string& huffmanCode);
    // Đặt deleteTree và traverse ở đây
    void deleteTree(HuffmanNode* node);
    void traverse(HuffmanNode* node, const string& code, xMap<char, string>& table);


private:
    HuffmanNode* root;
    int globalOrder = 0; 
};

template<int treeOrder>
class InventoryCompressor {
public:
    InventoryCompressor(InventoryManager* manager);
    ~InventoryCompressor();

    void buildHuffman();
    void printHuffmanTable();
    std::string productToString(const List1D<InventoryAttribute>& attributes, const std::string& name);
    std::string encodeHuffman(const List1D<InventoryAttribute>& attributes, const std::string& name);
    std::string decodeHuffman(const std::string& huffmanCode, List1D<InventoryAttribute>& attributesOutput, std::string& nameOutput);

private:
    xMap<char, std::string>* huffmanTable;
    InventoryManager* invManager;
    HuffmanTree<treeOrder>* tree;
};


#endif // INVENTORY_COMPRESSOR_H

template <int treeOrder>
HuffmanTree<treeOrder>::HuffmanTree() 
{
    root = nullptr;
    globalOrder = 0;
}

template <int treeOrder>
void HuffmanTree<treeOrder>::deleteTree(HuffmanNode* node) {
    if (!node) return;
    for (int i = 0; i < node->children.size(); ++i) {
        deleteTree(node->children.get(i));
    }
    delete node;
}

template <int treeOrder>
void HuffmanTree<treeOrder>::traverse(HuffmanNode* node, const string& code, xMap<char, string>& table) {
    if (!node) return;

    // Nếu là nút lá, lưu mã Huffman vào bảng
    if (node->children.empty()) {
        if (node->symbol != '\0') { // Đảm bảo không lưu dummy nodes
            table.put(node->symbol, code);
        }
        return;
    }

    // Duyệt qua các nút con
    for (int i = 0; i < node->children.size(); ++i) {
        // Sử dụng ký tự '0'-'9', 'a'-'z', 'A'-'Z' để mã hóa
        char nextCode;
        if (i < 10) {
            nextCode = '0' + i; // Số từ '0' đến '9'
        } else if (i < 36) {
            nextCode = 'a' + (i - 10); // Chữ cái thường từ 'a' đến 'z'
        } else if (i < 62) {
            nextCode = 'A' + (i - 36); // Chữ cái hoa từ 'A' đến 'Z'
        } else {
            throw std::runtime_error("Tree order exceeds supported encoding range.");
        }

        // Gọi đệ quy để duyệt tiếp các nút con
        traverse(node->children.get(i), code + nextCode, table);
    }
}

template <int treeOrder>
HuffmanTree<treeOrder>::~HuffmanTree()
{
    //TODO
    deleteTree(root);
}

template <int treeOrder>
void HuffmanTree<treeOrder>::build(XArrayList<pair<char, int>>& symbolsFreqs)
{
    //TODO
    if (symbolsFreqs.size() == 0) return; // Không có dữ liệu
    
    XArrayList<HuffmanNode*> nodes;
    
    // Bước 1: Khởi tạo các nút lá từ symbolsFreqs
    for (int i = 0; i < symbolsFreqs.size(); ++i) {
        char symbol = symbolsFreqs.get(i).first;
        int freq = symbolsFreqs.get(i).second;
        HuffmanNode* node = new HuffmanNode(symbol, freq);
        node->order = globalOrder++;
        nodes.add(node);
    }
    
    // Bước 2: Bổ sung dummy nodes nếu cần
    int L = nodes.size();
    int remainder = (L - 1) % (treeOrder - 1);
    if (remainder != 0) {
        int dummies = (treeOrder - 1) - remainder;
        for (int i = 0; i < dummies; ++i) {
            HuffmanNode* dummy = new HuffmanNode('\0', 0);
            dummy->order = globalOrder++;
            nodes.add(dummy);
        }
    }
    
    // Bước 3: Đưa tất cả vào Heap
    Heap<HuffmanNode*> heap([](HuffmanNode*& a, HuffmanNode*& b) -> int {
        if (a->freq != b->freq) return a->freq < b->freq ? -1 : 1;
        return a->order < b->order ? -1 : 1;
    });    
    
    for (int i = 0; i < nodes.size(); ++i) {
        heap.push(nodes.get(i));
    }
    
    // Bước 4: Xây dựng cây Huffman
    while (heap.size() > 1) {
        XArrayList<HuffmanNode*> selectedNodes;
        int take = std::min(treeOrder, heap.size());
        int totalFreq = 0;
        
        for (int i = 0; i < take; ++i) {
            HuffmanNode* node = heap.pop();
            totalFreq += node->freq;
            selectedNodes.add(node);
        }
        
        // *** Phải sort lại selectedNodes ***
        for (int i = 0; i < selectedNodes.size() - 1; ++i) {
            for (int j = i + 1; j < selectedNodes.size(); ++j) {
                HuffmanNode* a = selectedNodes.get(i);
                HuffmanNode* b = selectedNodes.get(j);
    
                if (a->freq > b->freq || (a->freq == b->freq && a->order > b->order)) {
                    selectedNodes.get(i) = b;
                    selectedNodes.get(j) = a;
                }
            }
        }
    
        HuffmanNode* internalNode = new HuffmanNode(totalFreq, selectedNodes);
        internalNode->order = globalOrder++; // nhớ gán order cho node mới luôn
        heap.push(internalNode);
    }
    
    
    // Bước 5: Nút còn lại là root
    root = heap.pop();
}

template <int treeOrder>
void HuffmanTree<treeOrder>::generateCodes(xMap<char, std::string> &table)
{
    //TODO
    if (root == nullptr) return;
    
    // Recursive helper function
    std::function<void(HuffmanNode*, const std::string&)> traverse = 
        [&](HuffmanNode* node, const std::string& code) {
            if (node->children.size() == 0) {
                // Leaf node, add code to table
                table.put(node->symbol, code);
                return;
            }
            
            // Internal node, traverse children
            for (int i = 0; i < node->children.size(); i++) {
                std::string childCode = code + std::to_string(i);
                traverse(node->children.get(i), childCode);
            }
        };
    
    traverse(root, "");
}

template <int treeOrder>
std::string HuffmanTree<treeOrder>::decode(const std::string &huffmanCode)
{
    //TODO
    if (root == nullptr) return "";

    if (root->children.size() == 0 && root->symbol != '\0') {
        return std::string(huffmanCode.length(), root->symbol);
    }

    std::stringstream decodedText;
    size_t position = 0;

    while (position < huffmanCode.length()) {
        HuffmanNode* traversalNode = root;

        while (traversalNode->children.size() > 0 && position < huffmanCode.length()) {
            char digit = huffmanCode[position++];
            int branchIndex;

            if (isdigit(digit)) {
                branchIndex = digit - '0';
            } else if (digit >= 'a' && digit <= 'f') {
                branchIndex = 10 + (digit - 'a');
            } else if (digit >= 'A' && digit <= 'F') {
                branchIndex = 10 + (digit - 'A');
            } else {
                // Return null character for invalid digit
                return std::string(1, '\x00');
            }

            if (branchIndex >= traversalNode->children.size()) {
                // Return null character for out-of-range branch
                return std::string(1, '\x00');
            }

            traversalNode = traversalNode->children.get(branchIndex);
        }

        if (traversalNode->symbol != '\0') {
            decodedText << traversalNode->symbol;
        } else {
            // Incomplete traversal (non-leaf reached)
            return std::string(1, '\x00');
        }
    }

    return decodedText.str();
}

template <int treeOrder>
InventoryCompressor<treeOrder>::InventoryCompressor(InventoryManager *manager) : invManager(manager), huffmanTable(nullptr), tree(nullptr)
{
    //TODO
    this->invManager = manager;
    this->huffmanTable = new xMap<char, std::string>(hashChar, 0.75, stringEqual, nullptr, charEqual, nullptr);
    this->tree = new HuffmanTree<treeOrder>();
}

template <int treeOrder>
InventoryCompressor<treeOrder>::~InventoryCompressor()
{
    //TODO
    // Giải phóng bộ nhớ được cấp phát cho bảng mã Huffman và cây Huffman
    delete huffmanTable;
    delete tree;
}

template <int treeOrder>
void InventoryCompressor<treeOrder>::buildHuffman()
{
    //TODO
    // Early return if inventory manager is empty
    if (invManager == nullptr || invManager->size() == 0) {
        return;
    }

    // Create character frequency mapping
    auto hashFunc = [](char& c, int capacity) -> int {
        return static_cast<int>(c) % capacity;
    };
    xMap<char, int> frequencyMap(hashFunc);
    
    // Count character frequencies across all products
    for (int productIdx = 0; productIdx < invManager->size(); productIdx++) {
        // Get product details
        std::string productName = invManager->getProductName(productIdx);
        List1D<InventoryAttribute> productAttrs = invManager->getProductAttributes(productIdx);
        
        // Convert to string representation
        std::string productString = productToString(productAttrs, productName);
        
        // Update character frequencies
        for (size_t i = 0; i < productString.length(); i++) {
            char c = productString[i];
            if (frequencyMap.containsKey(c)) {
                int currentFreq = frequencyMap.get(c);
                frequencyMap.put(c, currentFreq + 1);
            } else {
                frequencyMap.put(c, 1);
            }
        }
    }
    
    // Build frequency pair list for the Huffman tree builder
    XArrayList<std::pair<char, int>> charFrequencies;
    char allChars[256];  // Max possible ASCII characters
    int count = 0;

    DLinkedList<char> characters = frequencyMap.keys();
    for (char c : characters) {
    allChars[count++] = c;
    }

    for (int i = 0; i < count - 1; ++i) {
        for (int j = i + 1; j < count; ++j) {
            if (allChars[i] > allChars[j]) {
                char tmp = allChars[i];
                allChars[i] = allChars[j];
                allChars[j] = tmp;
            }
        }
    }

    for (int i = 0; i < count; ++i) {
        char c = allChars[i];
        charFrequencies.add(std::make_pair(c, frequencyMap.get(c)));
    }
    
    // Reset and rebuild Huffman table
    huffmanTable->clear();
    tree->build(charFrequencies);
    tree->generateCodes(*huffmanTable);
}

template <int treeOrder>
void InventoryCompressor<treeOrder>::printHuffmanTable() {
    DLinkedList<char> keyList = huffmanTable->keys();
    
    for (char key : keyList) {
        // Display character and its code
        std::string code = huffmanTable->get(key);
        
        if (key == '\x00') {
            std::cout << "'\\x00' : ";  
        } else if (isprint(key)) {
            std::cout << "'" << key << "' : ";  
        } else {
            std::cout << "char(" << static_cast<int>(key) << ") : ";  
        }
        
        std::cout << code << std::endl;
    }
}

template <int treeOrder>
std::string InventoryCompressor<treeOrder>::productToString(const List1D<InventoryAttribute> &attributes, const std::string &name)
{
    //TODO
    stringstream oss;
    oss << name << ":";
    for (int i = 0; i < attributes.size(); ++i) {
        const InventoryAttribute& attribute = attributes.get(i);
        oss << "(" << attribute.name << ": " << std::fixed << std::setprecision(6) << attribute.value << ")";
        if (i < attributes.size() - 1) {
            oss << ", ";
        }
    }
    return oss.str();
}

template <int treeOrder>
std::string InventoryCompressor<treeOrder>::encodeHuffman(const List1D<InventoryAttribute> &attributes, const std::string &name)
{
    //TODO
    string productString = productToString(attributes, name);

    string huffmanCode;
    for (char ch : productString) {
        if (huffmanTable->containsKey(ch)) {
            huffmanCode += huffmanTable->get(ch);
        } else {
            throw invalid_argument("Character not found in Huffman table: " + string(1, ch));
        }
    }

    return huffmanCode;
}

template <int treeOrder>
std::string InventoryCompressor<treeOrder>::decodeHuffman(const std::string &huffmanCode, List1D<InventoryAttribute> &attributesOutput, std::string &nameOutput)
{
    //TODO
    std::string decodedString = tree->decode(huffmanCode);

    size_t colonPos = decodedString.find(':');
    if (colonPos == std::string::npos) {
        throw std::invalid_argument("Invalid decoded string format: Missing ':' for product name.");
    }

    nameOutput = decodedString.substr(0, colonPos);
    std::string attributesPart = decodedString.substr(colonPos + 1);

    for (size_t i = 0; i < attributesPart.size();) {
        if (attributesPart[i] == '(') {
            size_t j = attributesPart.find(')', i);
            if (j == std::string::npos) {
                throw std::invalid_argument("Invalid format: Missing closing ')' for attribute.");
            }

            std::string attr = attributesPart.substr(i + 1, j - i - 1);
            size_t innerColon = attr.find(':');
            if (innerColon == std::string::npos) {
                throw std::invalid_argument("Invalid attribute format: Missing ':' inside ().");
            }

            std::string attrName = attr.substr(0, innerColon);
            double value = std::stod(attr.substr(innerColon + 1));
            attributesOutput.add(InventoryAttribute(attrName, value));

            i = j + 1;
            if (i < attributesPart.size() && attributesPart[i] == ',') {
                i += 2;
            }
        } else {
            ++i;
        }
    }
    return decodedString;
}
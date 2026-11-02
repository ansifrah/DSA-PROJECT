#pragma once

#include "../product.hpp"
#include <string>

struct Node
{
    Node *children[26];
    bool isEndOfWord;

    Node();
    bool containsKey(char k);
    void put(char k, Node *N);
    Node *get(char k);
};

class Trie
{
private:
    Node *root;

public:
    Trie();
    void insertIntoTrie(std::string name);
    void removeProductTrie(Product *product);
    Node *findPrefixNode(std::string prefix);
    void collectWords(Node *node, std::string currentWord);
    void searchByPrefix(std::string prefix);
};

void insertProductTrie(Product *product);
void removeProductTrie(Product *product);
void searchProductTrie(string prefix);
std::string normalizeProductKey(const std::string &name);
#include "Trie.hpp"
#include "product.hpp"
#include <iostream>

using namespace std;

Node::Node() : isEndOfWord(false)
{
    for (Node *&child : children)
    {
        child = nullptr;
    }
}

bool Node::containsKey(char k)
{
    return children[k - 'a'] != nullptr;
}

void Node::put(char k, Node *N)
{
    children[k - 'a'] = N;
}

Node *Node::get(char k)
{
    return children[k - 'a'];
}

Trie::Trie() : root(new Node()) {}

void Trie::insertIntoTrie(string name)
{
    Node *current = root;

    for (char ch : name)
    {
        if (!current->containsKey(ch))
        {
            current->put(ch, new Node());
        }

        current = current->get(ch);
    }

    current->isEndOfWord = true;
}

Node *Trie::findPrefixNode(string prefix)
{
    Node *current = root;

    for (char ch : prefix)
    {
        if (!current->containsKey(ch))
        {
            return nullptr;
        }

        current = current->get(ch);
    }

    return current;
}

void Trie::collectWords(Node *node, string currentWord)
{
    if (node == nullptr)
    {
        return;
    }

    if (node->isEndOfWord)
    {
        cout << GetProduct(currentWord)->name << endl;
    }

    for (int i = 0; i < 26; i++)
    {
        if (node->children[i] != nullptr)
        {
            char ch = 'a' + i;
            collectWords(node->children[i], currentWord + ch);
        }
    }
}

void Trie::searchByPrefix(string prefix)
{
    Node *prefixNode = findPrefixNode(prefix);

    if (prefixNode == nullptr)
    {
        cout << "No matching products found.\n";
        return;
    }

    cout << "Matching products:\n";
    collectWords(prefixNode, prefix);
}
#include <iostream>
#include <string>
using namespace std;

struct Node
{
    Node *children[26];
    bool isEndOfWord;

    Node()
    {
        isEndOfWord = false;

        for (int i = 0; i < 26; i++)
        {
            children[i] = nullptr;
        }
    }

    bool containsKey(char k)
    {
        return children[k - 'a'] != nullptr;
    }

    void put(char k, Node *N)
    {
        children[k - 'a'] = N;
    }

    Node *get(char k)
    {
        return children[k - 'a'];
    }
};

class Trie
{
private:
    Node *root;

public:
    Trie()
    {
        root = new Node();
    }

    void insertIntoTrie(string name)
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

    Node *findPrefixNode(string prefix)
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

    void collectWords(Node *node, string currentWord)
    {

        if (node == nullptr)
        {
            return;
        }

        if (node->isEndOfWord)
        {
            cout << currentWord << endl;
        }

        for (int i = 0; i < 26; i++)
        {

            if (node->children[i] != nullptr)
            {

                char ch = 'a' + i;

                collectWords(
                    node->children[i],
                    currentWord + ch);
            }
        }
    }

    void searchByPrefix(string prefix)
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
};
// int main() {

//     TrieNode* root = new TrieNode();

//     insertIntoTrie(root, "Laptop");
//     insertIntoTrie(root, "Lapdesk");
//     insertIntoTrie(root, "Lamp");
//     insertIntoTrie(root, "Mouse");
//     insertIntoTrie(root, "Monitor");
//     insertIntoTrie(root, "Keyboard");

//     string prefix;

//     cout << "Enter product prefix: ";
//     cin >> prefix;

//     searchByPrefix(root, prefix);

//     return 0;
// }
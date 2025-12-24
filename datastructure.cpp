#include <iostream>
#include <vector>
#include <string>

using namespace std;

class TrieNode {
public:
    TrieNode* children[26];
    bool isEndOfWord;

    TrieNode() {
        isEndOfWord = false;
        for (int i = 0; i < 26; i++)
            children[i] = nullptr;
    }
};


class Trie {
private:
    TrieNode* root;

    void autoCompleteHelper(TrieNode* node, string prefix, vector<string>& results) {
        if (node->isEndOfWord)
            results.push_back(prefix);

        for (int i = 0; i < 26; i++) {
            if (node->children[i]) {
                char nextChar = 'a' + i;
                autoCompleteHelper(node->children[i], prefix + nextChar, results);
            }
        }
    }

public:
    Trie() { root = new TrieNode(); }

    void insert(string word) {
        TrieNode* node = root;
        for (char c : word) {
            int index = c - 'a';
            if (!node->children[index])
                node->children[index] = new TrieNode();
            node = node->children[index];
        }
        node->isEndOfWord = true;
    }

    vector<string> getAutoCompleteSuggestions(string prefix) {
        TrieNode* node = root;
        vector<string> results;

        for (char c : prefix) {
            int index = c - 'a';
            if (!node->children[index])
                return results; // No suggestions
            node = node->children[index];
        }

        autoCompleteHelper(node, prefix, results);
        return results;
    }
};


int main() {
    Trie trie;
    trie.insert("apple");
    trie.insert("app");
    trie.insert("application");
    trie.insert("apply");
    trie.insert("bat");
    trie.insert("ball");
    trie.insert("batman");

    string prefix;
    cout << "Enter prefix to search: ";
    cin >> prefix;

    vector<string> suggestions = trie.getAutoCompleteSuggestions(prefix);

    if (suggestions.empty())
        cout << "No suggestions found for \"" << prefix << "\"\n";
    else {
        cout << "Suggestions for \"" << prefix << "\":\n";
        for (string word : suggestions)
            cout << " - " << word << endl;
    }

    return 0;
}



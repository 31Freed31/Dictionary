#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>

struct TrieNode {
    bool isEnd = false;
    std::unordered_map<char, TrieNode*> next;
};

class Trie {
public:
    Trie() { root = new TrieNode(); }

    void insert(const std::string& word) {
        TrieNode* node = root;
        for (char c : word) {
            if (!node->next.count(c)) {
                node->next[c] = new TrieNode();
            }
            node = node->next[c];
        }
        node->isEnd = true;
    }

    std::vector<std::string> autocomplete(const std::string& prefix) {
        TrieNode* node = root;
        for (char c : prefix) {
            if (!node->next.count(c)) {
                return {};
            }
            node = node->next[c];
        }

        std::vector<std::string> results;
        dfs(node, prefix, results);
        return results;
    }

private:
    TrieNode* root;

    void dfs(TrieNode* node, std::string word, std::vector<std::string>& results) {
        if (node->isEnd) {
            results.push_back(word);
        }
        for (auto& pair : node->next) {
            char c = pair.first;
            TrieNode* nextNode = pair.second;
            dfs(nextNode, word + c, results);
        }
    }
};

int main() {
    Trie trie;

    std::vector<std::string> dictionary = {
        "hello", "help", "helium", "hero", "herald", "heat", "heap", "height"
    };
    for (auto& word : dictionary) {
        trie.insert(word);
    }

    std::string input;
    while (true) {
        std::cout << "\nEnter prefix (or exit to quit): ";
        std::cin >> input;
        if (input == "exit") break;

        auto results = trie.autocomplete(input);
        if (results.empty()) {
            std::cout << "No words with this prefix.\n";
        }
        else {
            std::cout << "Suggestions:\n";
            for (size_t i = 0; i < results.size(); i++) {
                std::cout << i + 1 << ". " << results[i] << "\n";
            }
        }
    }
}

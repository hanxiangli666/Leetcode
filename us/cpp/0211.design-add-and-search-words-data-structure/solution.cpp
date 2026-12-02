// Created by James at 2026/12/02 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/design-add-and-search-words-data-structure/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class WordDictionary {
public:
    WordDictionary() : root(new Node()) {}

    void addWord(string word) {
        Node* cur = root;
        for (char c : word) {
            int i = c - 'a';
            if (!cur->next[i]) cur->next[i] = new Node();
            cur = cur->next[i];
        }
        cur->isEnd = true;
    }

    bool search(string word) {
        return dfs(root, word, 0);
    }

private:
    struct Node {
        Node* next[26] = {nullptr};
        bool isEnd = false;
    };
    Node* root;

    // 遇到 '.' 就把 26 个分支都试一遍
    bool dfs(Node* node, const string& word, int i) {
        if (!node) return false;
        if (i == (int)word.size()) return node->isEnd;
        char c = word[i];
        if (c != '.') return dfs(node->next[c - 'a'], word, i + 1);
        for (Node* child : node->next) {
            if (child && dfs(child, word, i + 1)) return true;
        }
        return false;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<WordDictionary> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "WordDictionary", [&](const vector<string> &) {
				obj = make_unique<WordDictionary>();
				output.push_back("null");
			} },
			{ "addWord", [&](const vector<string> &method_params) {
				string word = LeetCodeIO::deserialize<string>(method_params, 0);
				obj->addWord(word);
				output.push_back("null");
			} },
			{ "search", [&](const vector<string> &method_params) {
				string word = LeetCodeIO::deserialize<string>(method_params, 0);
				output.push_back(LeetCodeIO::serialize(obj->search(word)));
			} },
		};
		if (method_names.size() != params.size()) {
			throw LeetCodeIO::Error("method and parameter counts differ");
		}
		for (size_t i = 0; i < method_names.size(); ++i) {
			auto method_params = LeetCodeIO::split_array(params[i]);
			methods.at(method_names[i])(method_params);
		}
		cout << "\noutput: " << LeetCodeIO::join_array(output) << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

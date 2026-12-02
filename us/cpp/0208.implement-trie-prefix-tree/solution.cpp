// Created by James at 2026/12/02 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/implement-trie-prefix-tree/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Trie {
public:
    Trie() : root(new Node()) {}

    void insert(string word) {
        Node* cur = root;
        for (char c : word) {
            int i = c - 'a';
            if (!cur->next[i]) cur->next[i] = new Node();
            cur = cur->next[i];
        }
        cur->isEnd = true;
    }

    bool search(string word) {
        Node* node = find(word);
        return node && node->isEnd;
    }

    bool startsWith(string prefix) {
        return find(prefix) != nullptr;
    }

private:
    struct Node {
        Node* next[26] = {nullptr};
        bool isEnd = false;
    };
    Node* root;

    // 沿着字符串往下走，走不通返回 nullptr
    Node* find(const string& s) {
        Node* cur = root;
        for (char c : s) {
            cur = cur->next[c - 'a'];
            if (!cur) return nullptr;
        }
        return cur;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<Trie> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "Trie", [&](const vector<string> &) {
				obj = make_unique<Trie>();
				output.push_back("null");
			} },
			{ "insert", [&](const vector<string> &method_params) {
				string word = LeetCodeIO::deserialize<string>(method_params, 0);
				obj->insert(word);
				output.push_back("null");
			} },
			{ "search", [&](const vector<string> &method_params) {
				string word = LeetCodeIO::deserialize<string>(method_params, 0);
				output.push_back(LeetCodeIO::serialize(obj->search(word)));
			} },
			{ "startsWith", [&](const vector<string> &method_params) {
				string prefix = LeetCodeIO::deserialize<string>(method_params, 0);
				output.push_back(LeetCodeIO::serialize(obj->startsWith(prefix)));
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

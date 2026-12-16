// Created by James at 2026/12/16 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/replace-words/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    struct Node {
        Node* next[26] = {};
        bool end = false;
    };
public:
    string replaceWords(vector<string>& dictionary, string sentence) {
        Node* root = new Node();
        for (auto& w : dictionary) {
            Node* p = root;
            for (char c : w) {
                if (!p->next[c - 'a']) p->next[c - 'a'] = new Node();
                p = p->next[c - 'a'];
            }
            p->end = true;
        }
        stringstream ss(sentence);
        string word, ans;
        while (ss >> word) {
            // 沿字典树走，遇到第一个词根就停
            Node* p = root;
            int len = 0;
            for (char c : word) {
                p = p->next[c - 'a'];
                if (!p) break;
                len++;
                if (p->end) break;
            }
            if (!ans.empty()) ans += ' ';
            ans += (p && p->end) ? word.substr(0, len) : word;
        }
        return ans;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<string> dictionary = LeetCodeIO::deserialize<vector<string>>(cin);
		string sentence = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.replaceWords(dictionary, sentence);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

// Created by James at 2026/12/02 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/word-pattern/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    bool wordPattern(string pattern, string s) {
        // 拆出单词
        vector<string> words;
        stringstream ss(s);
        string w;
        while (ss >> w) words.push_back(w);
        if (words.size() != pattern.size()) return false;

        // 双向映射：字母 -> 单词，单词 -> 字母，必须一一对应
        unordered_map<char, string> p2w;
        unordered_map<string, char> w2p;
        for (int i = 0; i < (int)pattern.size(); i++) {
            char c = pattern[i];
            const string& word = words[i];
            if (p2w.count(c) && p2w[c] != word) return false;
            if (w2p.count(word) && w2p[word] != c) return false;
            p2w[c] = word;
            w2p[word] = c;
        }
        return true;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string pattern = LeetCodeIO::deserialize<string>(cin);
		string s = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.wordPattern(pattern, s);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

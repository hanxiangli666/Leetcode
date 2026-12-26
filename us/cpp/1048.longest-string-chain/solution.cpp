// Created by James at 2026/12/26 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/longest-string-chain/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int longestStrChain(vector<string>& words) {
        // 按长度从短到长处理，轮到一个词时，比它短一个字母的词都已经算好。
        sort(words.begin(), words.end(), [](const string& a, const string& b) {
            return a.size() < b.size();
        });
        // dp[w]：以单词 w 结尾的最长字符串链有几个词。
        unordered_map<string, int> dp;
        int best = 0;
        for (const string& w : words) {
            int len = 1;
            // 反过来想：删掉 w 的某一个字母，看剩下的词在不在。
            for (int i = 0; i < (int)w.size(); ++i) {
                auto it = dp.find(w.substr(0, i) + w.substr(i + 1));
                if (it != dp.end()) len = max(len, it->second + 1);
            }
            dp[w] = len;
            best = max(best, len);
        }
        return best;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<string> words = LeetCodeIO::deserialize<vector<string>>(cin);

		Solution obj;
		auto res = obj.longestStrChain(words);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

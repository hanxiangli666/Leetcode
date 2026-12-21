// Created by James at 2026/12/21 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/word-break-ii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 从 start 开始枚举第一个单词，剩下的部分交给递归，结果用备忘录存起来
    vector<string> wordBreak(string s, vector<string>& wordDict) {
        dict = unordered_set<string>(wordDict.begin(), wordDict.end());
        return dfs(s, 0);
    }

private:
    unordered_set<string> dict;
    unordered_map<int, vector<string>> memo;

    // 返回 s[start..] 的所有拆法
    vector<string> dfs(const string& s, int start) {
        if (start == (int)s.size()) return {""};
        auto it = memo.find(start);
        if (it != memo.end()) return it->second;
        vector<string> res;
        for (int len = 1; start + len <= (int)s.size(); len++) {
            string word = s.substr(start, len);
            if (!dict.count(word)) continue;
            for (const string& rest : dfs(s, start + len)) {
                // 后面没有内容时不加空格
                res.push_back(rest.empty() ? word : word + " " + rest);
            }
        }
        return memo[start] = res;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s = LeetCodeIO::deserialize<string>(cin);
		vector<string> wordDict = LeetCodeIO::deserialize<vector<string>>(cin);

		Solution obj;
		auto res = obj.wordBreak(s, wordDict);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

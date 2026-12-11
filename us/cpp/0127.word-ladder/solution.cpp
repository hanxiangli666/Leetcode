// Created by James at 2026/12/11 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/word-ladder/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// BFS：单词是节点，差一个字母就连边。每次把当前词逐位换成 a..z，
// 命中字典就入队并从字典删除（相当于标记访问）。返回的是路径上的单词数。
class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> dict(wordList.begin(), wordList.end());
        if (!dict.count(endWord)) return 0;

        queue<string> q;
        q.push(beginWord);
        dict.erase(beginWord);
        for (int len = 1; !q.empty(); len++) {
            for (int sz = q.size(); sz > 0; sz--) {
                string cur = q.front();
                q.pop();
                if (cur == endWord) return len;
                for (int i = 0; i < (int)cur.size(); i++) {
                    char old = cur[i];
                    for (char c = 'a'; c <= 'z'; c++) {
                        if (c == old) continue;
                        cur[i] = c;
                        if (dict.erase(cur)) q.push(cur);
                    }
                    cur[i] = old;
                }
            }
        }
        return 0;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string beginWord = LeetCodeIO::deserialize<string>(cin);
		string endWord = LeetCodeIO::deserialize<string>(cin);
		vector<string> wordList = LeetCodeIO::deserialize<vector<string>>(cin);

		Solution obj;
		auto res = obj.ladderLength(beginWord, endWord, wordList);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

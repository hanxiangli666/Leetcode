// Created by James at 2026/12/21 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/split-a-string-into-the-max-number-of-unique-substrings/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 每次从当前位置切一段没用过的子串，求最多能切几段
    int maxUniqueSplit(string s) {
        backtrack(s, 0);
        return best;
    }

private:
    int best = 0;
    unordered_set<string> used;

    void backtrack(const string& s, int start) {
        int n = s.size();
        // 剩下每个字符各成一段也超不过当前最优，剪掉
        if ((int)used.size() + n - start <= best) return;
        if (start == n) {
            best = used.size();
            return;
        }
        for (int len = 1; start + len <= n; len++) {
            string part = s.substr(start, len);
            if (!used.insert(part).second) continue;
            backtrack(s, start + len);
            used.erase(part);
        }
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.maxUniqueSplit(s);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

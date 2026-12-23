// Created by James at 2026/12/23 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/total-appeal-of-a-string/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 每个字符只在「它是子串里第一次出现」时算一次贡献：
    // 左端点在上一个相同字符之后、右端点任意，个数是 (i - last) * (n - i)
    long long appealSum(string s) {
        int n = s.size();
        vector<int> last(26, -1);  // 每个字母上一次出现的下标
        long long total = 0;
        for (int i = 0; i < n; i++) {
            int c = s[i] - 'a';
            total += 1LL * (i - last[c]) * (n - i);
            last[c] = i;
        }
        return total;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.appealSum(s);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

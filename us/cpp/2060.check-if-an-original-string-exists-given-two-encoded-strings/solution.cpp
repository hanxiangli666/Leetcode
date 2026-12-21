// Created by James at 2026/12/20 23:05
// leetgo: 1.5.2
// https://leetcode.com/problems/check-if-an-original-string-exists-given-two-encoded-strings/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 状态 (i, j, diff)：diff = s1 已展开长度 − s2 已展开长度，多出来的都是由数字产生的通配符。
    // 永远只推进落后的一方，所以 |diff| 不超过 999
    bool possiblyEquals(string s1, string s2) {
        a = s1;
        b = s2;
        seen.assign((a.size() + 1) * (b.size() + 1), bitset<2001>());
        return dfs(0, 0, 0);
    }

private:
    string a, b;
    vector<bitset<2001>> seen;  // 走过且失败的状态

    bool dfs(int i, int j, int diff) {
        int n = a.size(), m = b.size();
        if (i == n && j == m) return diff == 0;
        auto& vis = seen[i * (m + 1) + j];
        if (vis[diff + 1000]) return false;
        vis[diff + 1000] = true;

        if (diff < 0 || (diff == 0 && i < n && isdigit(a[i]))) {
            // s1 落后，推进 s1
            if (i == n) return false;
            if (isalpha(a[i])) return dfs(i + 1, j, diff + 1);
            for (int p = i, num = 0; p < n && isdigit(a[p]); p++) {
                num = num * 10 + (a[p] - '0');
                if (dfs(p + 1, j, diff + num)) return true;
            }
            return false;
        }
        if (diff > 0 || (j < m && isdigit(b[j]))) {
            // s2 落后，推进 s2
            if (j == m) return false;
            if (isalpha(b[j])) return dfs(i, j + 1, diff - 1);
            for (int p = j, num = 0; p < m && isdigit(b[p]); p++) {
                num = num * 10 + (b[p] - '0');
                if (dfs(i, p + 1, diff - num)) return true;
            }
            return false;
        }
        // 长度对齐且两边都是字母，必须相同
        return i < n && j < m && a[i] == b[j] && dfs(i + 1, j + 1, 0);
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s1 = LeetCodeIO::deserialize<string>(cin);
		string s2 = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.possiblyEquals(s1, s2);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

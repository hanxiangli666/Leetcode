// Created by James at 2026/12/27 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/ugly-number-ii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int nthUglyNumber(int n) {
        // ugly[i]：从小到大第 i + 1 个丑数。
        vector<int> ugly(n);
        ugly[0] = 1;
        // p2、p3、p5：下一个要拿去乘 2、乘 3、乘 5 的丑数的位置。
        int p2 = 0, p3 = 0, p5 = 0;
        for (int i = 1; i < n; ++i) {
            int a = ugly[p2] * 2, b = ugly[p3] * 3, c = ugly[p5] * 5;
            ugly[i] = min({a, b, c});
            // 用三个 if 而不是 else if：6 = 2×3 = 3×2，两个指针要一起走，才不会重复。
            if (ugly[i] == a) ++p2;
            if (ugly[i] == b) ++p3;
            if (ugly[i] == c) ++p5;
        }
        return ugly[n - 1];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.nthUglyNumber(n);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

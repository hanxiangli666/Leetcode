// Created by James at 2026/12/28 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/domino-and-tromino-tiling/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int numTilings(int n) {
        const int MOD = 1e9 + 7;
        // full[i]：前 i 列正好铺满的方法数。
        // half[i]：前 i-1 列铺满、第 i 列只铺了一格（上或下，两种合在一起算）的方法数。
        vector<long long> full(n + 1, 0), half(n + 1, 0);
        full[0] = 1;
        full[1] = 1;
        for (int i = 2; i <= n; ++i) {
            // 缺一格的样子：在铺满 i-2 列后放一块 L 形（两个方向），或在上一个缺口里横放一块多米诺。
            half[i] = (2 * full[i - 2] + half[i - 1]) % MOD;
            // 铺满：竖放一块、横放两块，或者用一块 L 形把上一个缺口补齐。
            full[i] = (full[i - 1] + full[i - 2] + half[i - 1]) % MOD;
        }
        return full[n];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.numTilings(n);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

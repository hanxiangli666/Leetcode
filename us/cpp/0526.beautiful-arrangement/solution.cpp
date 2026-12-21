// Created by James at 2026/12/21 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/beautiful-arrangement/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 逐个位置选数，位置从 1 开始编号
    int countArrangement(int n) {
        used.assign(n + 1, false);
        return backtrack(n, 1);
    }

private:
    vector<bool> used;

    int backtrack(int n, int pos) {
        if (pos > n) return 1;
        int count = 0;
        for (int num = 1; num <= n; num++) {
            // 数和位置必须有一方能整除另一方
            if (used[num] || (pos % num != 0 && num % pos != 0)) continue;
            used[num] = true;
            count += backtrack(n, pos + 1);
            used[num] = false;
        }
        return count;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.countArrangement(n);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

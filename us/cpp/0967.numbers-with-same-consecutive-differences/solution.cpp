// Created by James at 2026/12/21 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/numbers-with-same-consecutive-differences/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 从最高位开始逐位加数字，下一位只能是上一位加 k 或减 k
    vector<int> numsSameConsecDiff(int n, int k) {
        // 首位不能是 0
        for (int d = 1; d <= 9; d++) backtrack(d, n - 1, k);
        return res;
    }

private:
    vector<int> res;

    void backtrack(int num, int left, int k) {
        if (left == 0) {
            res.push_back(num);
            return;
        }
        int last = num % 10;
        if (last + k <= 9) backtrack(num * 10 + last + k, left - 1, k);
        // k 为 0 时加减结果相同，只走一次
        if (k != 0 && last - k >= 0) backtrack(num * 10 + last - k, left - 1, k);
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);
		int k = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.numsSameConsecDiff(n, k);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

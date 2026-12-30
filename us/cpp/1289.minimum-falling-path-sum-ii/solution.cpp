// Created by James at 2026/12/30 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/minimum-falling-path-sum-ii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int minFallingPathSum(vector<vector<int>>& grid) {
        // 只记上一行的最小值、它在哪一列、以及第二小的值
        int min1 = 0, min2 = 0, col = -1;
        for (auto& row : grid) {
            int a = INT_MAX, b = INT_MAX, c = -1;
            for (int j = 0; j < (int)row.size(); j++) {
                // 和上一行最小值同列时，只能接第二小的
                int v = row[j] + (j == col ? min2 : min1);
                if (v < a) {
                    b = a;
                    a = v;
                    c = j;
                } else if (v < b) {
                    b = v;
                }
            }
            min1 = a;
            min2 = b;
            col = c;
        }
        return min1;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<int>> grid = LeetCodeIO::deserialize<vector<vector<int>>>(cin);

		Solution obj;
		auto res = obj.minFallingPathSum(grid);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

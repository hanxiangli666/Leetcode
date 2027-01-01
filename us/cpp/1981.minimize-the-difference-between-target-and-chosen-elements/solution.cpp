// Created by James at 2027/01/01 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/minimize-the-difference-between-target-and-chosen-elements/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int minimizeTheDifference(vector<vector<int>>& mat, int target) {
        // 最多 70 行，每个数最大 70，总和不超过 4900
        const int MAX_SUM = 4900;
        // can[s] 为 1：看过的每一行各选一个数，能凑出总和 s
        bitset<MAX_SUM + 1> can;
        can[0] = 1;
        for (auto& row : mat) {
            bitset<MAX_SUM + 1> next;
            // 这一行选 v，原来能凑出的每个总和都加 v，也就是整体左移 v 位
            for (int v : row) next |= can << v;
            can = next;
        }
        int ans = INT_MAX;
        for (int s = 0; s <= MAX_SUM; s++) {
            if (can[s]) ans = min(ans, abs(s - target));
        }
        return ans;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<int>> mat = LeetCodeIO::deserialize<vector<vector<int>>>(cin);
		int target = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.minimizeTheDifference(mat, target);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

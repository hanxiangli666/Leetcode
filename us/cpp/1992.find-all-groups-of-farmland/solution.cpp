// Created by James at 2026/12/15 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/find-all-groups-of-farmland/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size(), n = land[0].size();
        vector<vector<int>> groups;
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                // 只有左上角：自己是农田，上面和左边都不是
                if (land[r][c] == 0) continue;
                if (r > 0 && land[r - 1][c] == 1) continue;
                if (c > 0 && land[r][c - 1] == 1) continue;
                int bottom = r, right = c;
                while (bottom + 1 < m && land[bottom + 1][c] == 1) ++bottom;
                while (right + 1 < n && land[r][right + 1] == 1) ++right;
                groups.push_back({r, c, bottom, right});
            }
        }
        return groups;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<int>> land = LeetCodeIO::deserialize<vector<vector<int>>>(cin);

		Solution obj;
		auto res = obj.findFarmland(land);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

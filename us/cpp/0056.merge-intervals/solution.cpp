// Created by James at 2026/12/07 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/merge-intervals/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end());
        vector<vector<int>> res;
        for (auto& cur : intervals) {
            if (!res.empty() && cur[0] <= res.back()[1]) {
                // cur may be fully inside the last interval, so take the max
                res.back()[1] = max(res.back()[1], cur[1]);
            } else {
                res.push_back(cur);
            }
        }
        return res;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<int>> intervals = LeetCodeIO::deserialize<vector<vector<int>>>(cin);

		Solution obj;
		auto res = obj.merge(intervals);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

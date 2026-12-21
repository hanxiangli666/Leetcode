// Created by James at 2026/12/20 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/combination-sum-ii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 有重复、不可复选：排序 + 同层跳过相同值，递归传 i+1
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());
        backtrack(candidates, 0, target);
        return res;
    }

private:
    vector<vector<int>> res;
    vector<int> track;

    void backtrack(const vector<int>& c, int start, int remain) {
        if (remain == 0) {
            res.push_back(track);
            return;
        }
        for (int i = start; i < (int)c.size() && c[i] <= remain; i++) {
            if (i > start && c[i] == c[i - 1]) continue;
            track.push_back(c[i]);
            backtrack(c, i + 1, remain - c[i]);
            track.pop_back();
        }
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> candidates = LeetCodeIO::deserialize<vector<int>>(cin);
		int target = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.combinationSum2(candidates, target);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

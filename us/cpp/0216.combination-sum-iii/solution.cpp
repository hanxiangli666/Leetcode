// Created by James at 2026/12/20 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/combination-sum-iii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 从 1..9 里选 k 个不重复的数，和为 n
    vector<vector<int>> combinationSum3(int k, int n) {
        backtrack(1, k, n);
        return res;
    }

private:
    vector<vector<int>> res;
    vector<int> track;

    void backtrack(int start, int k, int remain) {
        if ((int)track.size() == k) {
            if (remain == 0) res.push_back(track);
            return;
        }
        for (int i = start; i <= 9 && i <= remain; i++) {
            track.push_back(i);
            backtrack(i + 1, k, remain - i);
            track.pop_back();
        }
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int k = LeetCodeIO::deserialize<int>(cin);
		int n = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.combinationSum3(k, n);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

// Created by James at 2026/12/20 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/combinations/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 子集树只收集第 k 层的节点
    vector<vector<int>> combine(int n, int k) {
        backtrack(1, n, k);
        return res;
    }

private:
    vector<vector<int>> res;
    vector<int> track;

    void backtrack(int start, int n, int k) {
        if ((int)track.size() == k) {
            res.push_back(track);
            return;
        }
        // 剩下的数不够凑满 k 个就不用再试
        for (int i = start; i <= n - (k - (int)track.size()) + 1; i++) {
            track.push_back(i);
            backtrack(i + 1, n, k);
            track.pop_back();
        }
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);
		int k = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.combine(n, k);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

// Created by James at 2026/12/26 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/maximum-length-of-pair-chain/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int findLongestChain(vector<vector<int>>& pairs) {
        // 按右端点从小到大排：结尾越早，后面能接的数对越多。
        sort(pairs.begin(), pairs.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[1] < b[1];
        });
        // last：当前链最后一个数对的右端点。
        int last = INT_MIN, count = 0;
        for (const auto& p : pairs) {
            // 必须严格大于，[1,2] 后面不能接 [2,3]。
            if (p[0] > last) {
                last = p[1];
                ++count;
            }
        }
        return count;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<int>> pairs = LeetCodeIO::deserialize<vector<vector<int>>>(cin);

		Solution obj;
		auto res = obj.findLongestChain(pairs);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

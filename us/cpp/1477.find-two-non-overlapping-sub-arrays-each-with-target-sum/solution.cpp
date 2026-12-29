// Created by James at 2026/12/29 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/find-two-non-overlapping-sub-arrays-each-with-target-sum/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int minSumOfLengths(vector<int>& arr, int target) {
        int n = arr.size();
        const int INF = 1e9;
        // best[i]：只看前 i 个数，和为 target 的最短子数组长度
        vector<int> best(n + 1, INF);
        int ans = INF;
        int left = 0, sum = 0;
        for (int right = 0; right < n; right++) {
            sum += arr[right];
            while (sum > target) sum -= arr[left++];  // 全是正数，超了就缩左边
            best[right + 1] = best[right];
            if (sum == target) {
                int len = right - left + 1;
                // 当前这段从 left 开始，另一段只能在前 left 个数里找
                ans = min(ans, best[left] + len);
                best[right + 1] = min(best[right + 1], len);
            }
        }
        return ans >= INF ? -1 : ans;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> arr = LeetCodeIO::deserialize<vector<int>>(cin);
		int target = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.minSumOfLengths(arr, target);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

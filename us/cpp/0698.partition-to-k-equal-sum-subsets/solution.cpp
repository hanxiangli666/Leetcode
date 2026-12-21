// Created by James at 2026/12/20 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/partition-to-k-equal-sum-subsets/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 桶的视角：一个桶一个桶地装满，用位掩码记录哪些数已用，并记忆失败的状态
    bool canPartitionKSubsets(vector<int>& nums, int k) {
        int sum = accumulate(nums.begin(), nums.end(), 0);
        if (sum % k != 0) return false;
        target = sum / k;
        sort(nums.rbegin(), nums.rend());
        if (nums[0] > target) return false;
        n = nums.size();
        return dfs(nums, k, 0, 0, 0);
    }

private:
    int target = 0, n = 0;
    unordered_set<int> failed;

    bool dfs(const vector<int>& nums, int k, int bucket, int start, int used) {
        if (k == 0) return true;
        if (bucket == target) {
            // 当前桶装满，换下一个桶，从头开始选
            if (failed.count(used)) return false;
            bool ok = dfs(nums, k - 1, 0, 0, used);
            if (!ok) failed.insert(used);
            return ok;
        }
        for (int i = start; i < n; i++) {
            if (used >> i & 1) continue;
            if (bucket + nums[i] > target) continue;
            if (dfs(nums, k, bucket + nums[i], i + 1, used | (1 << i))) return true;
        }
        return false;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);
		int k = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.canPartitionKSubsets(nums, k);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

// Created by James at 2026/12/10 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/contains-duplicate-iii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    bool containsNearbyAlmostDuplicate(vector<int>& nums, int indexDiff, int valueDiff) {
        set<long long> window;  // values of the last indexDiff elements, ordered
        for (int i = 0; i < (int)nums.size(); i++) {
            long long x = nums[i];
            // smallest value >= x - valueDiff; check it is <= x + valueDiff
            auto it = window.lower_bound(x - valueDiff);
            if (it != window.end() && *it <= x + valueDiff) return true;
            window.insert(x);
            if ((int)window.size() > indexDiff) window.erase((long long)nums[i - indexDiff]);
        }
        return false;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);
		int indexDiff = LeetCodeIO::deserialize<int>(cin);
		int valueDiff = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.containsNearbyAlmostDuplicate(nums, indexDiff, valueDiff);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

// Created by James at 2026/12/12 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/capacity-to-ship-packages-within-d-days/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// 对答案二分：运力越大天数越少。运力至少能装下最重的一件，最多一天全装完。
class Solution {
    int daysNeeded(vector<int>& weights, int capacity) {
        int days = 1, load = 0;
        for (int w : weights) {
            if (load + w > capacity) {  // 今天装不下，换到明天
                days++;
                load = 0;
            }
            load += w;
        }
        return days;
    }

public:
    int shipWithinDays(vector<int>& weights, int days) {
        int left = *max_element(weights.begin(), weights.end());
        int right = accumulate(weights.begin(), weights.end(), 0);
        while (left < right) {
            int mid = left + (right - left) / 2;
            if (daysNeeded(weights, mid) <= days) right = mid;
            else left = mid + 1;
        }
        return left;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> weights = LeetCodeIO::deserialize<vector<int>>(cin);
		int days = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.shipWithinDays(weights, days);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

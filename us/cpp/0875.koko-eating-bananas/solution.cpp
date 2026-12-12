// Created by James at 2026/12/12 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/koko-eating-bananas/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// 对答案二分：速度越快用时越少，找能在 h 小时内吃完的最小速度（左边界）。
class Solution {
    long long hoursNeeded(vector<int>& piles, int speed) {
        long long hours = 0;
        for (int p : piles) hours += (p + (long long)speed - 1) / speed;  // 向上取整
        return hours;
    }

public:
    int minEatingSpeed(vector<int>& piles, int h) {
        int left = 1, right = *max_element(piles.begin(), piles.end());
        while (left < right) {
            int mid = left + (right - left) / 2;
            if (hoursNeeded(piles, mid) <= h) right = mid;
            else left = mid + 1;
        }
        return left;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> piles = LeetCodeIO::deserialize<vector<int>>(cin);
		int h = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.minEatingSpeed(piles, h);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

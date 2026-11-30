// Created by James at 2026/11/30 01:12
// leetgo: 1.5.2
// https://leetcode.com/problems/car-fleet/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int carFleet(int target, vector<int>& position, vector<int>& speed) {
        int n = position.size();
        vector<pair<int, double>> cars(n);  // {位置, 到终点用时}
        for (int i = 0; i < n; ++i) {
            cars[i] = {position[i], double(target - position[i]) / speed[i]};
        }
        sort(cars.begin(), cars.end(), greater<>());  // 离终点近的在前
        int fleets = 0;
        double slowest = 0;  // 前方车队到终点的用时
        for (auto& [pos, t] : cars) {
            if (t > slowest) {  // 追不上前面的车队，自成一队
                ++fleets;
                slowest = t;
            }
        }
        return fleets;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int target = LeetCodeIO::deserialize<int>(cin);
		vector<int> position = LeetCodeIO::deserialize<vector<int>>(cin);
		vector<int> speed = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.carFleet(target, position, speed);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

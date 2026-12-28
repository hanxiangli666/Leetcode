// Created by James at 2026/12/28 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/minimum-lights-to-illuminate-a-road/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        // diff：差分数组。每盏好灯照亮一段，只在段头 +1、段尾后一格 -1，最后累加就知道每格亮不亮。
        vector<int> diff(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            if (lights[i] == 0) continue;
            diff[max(0, i - lights[i])] += 1;
            diff[min(n - 1, i + lights[i]) + 1] -= 1;
        }
        vector<bool> lit(n);
        int cover = 0;
        for (int i = 0; i < n; ++i) {
            cover += diff[i];
            lit[i] = cover > 0;
        }
        // 从左往右找第一个还黑着的格子 i：新灯装在 i+1 最划算，一次照亮 i、i+1、i+2。
        int added = 0;
        for (int i = 0; i < n;) {
            if (lit[i]) {
                ++i;
            } else {
                ++added;
                i += 3;
            }
        }
        return added;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> lights = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.minLights(lights);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

// Created by James at 2026/12/29 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/maximum-number-of-events-that-can-be-attended-ii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int maxValue(vector<vector<int>>& events, int k) {
        // 按结束日排序，这样「能接在前面的会议」总是排在前面的一段
        sort(events.begin(), events.end(),
             [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; });
        int n = events.size();

        // before[i]：前 i 个会议里，结束日早于第 i 个会议开始日的有几个
        vector<int> before(n);
        for (int i = 0; i < n; i++) {
            before[i] = lower_bound(events.begin(), events.begin() + i, events[i][0],
                                    [](const vector<int>& e, int day) { return e[1] < day; }) -
                        events.begin();
        }

        // prev[i] / cur[i]：只看前 i 个会议，最多参加 j-1 / j 个时的最大价值
        vector<int> prev(n + 1, 0), cur(n + 1, 0);
        for (int j = 1; j <= k; j++) {
            for (int i = 0; i < n; i++) {
                cur[i + 1] = max(cur[i], prev[before[i]] + events[i][2]);
            }
            swap(prev, cur);
        }
        return prev[n];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<int>> events = LeetCodeIO::deserialize<vector<vector<int>>>(cin);
		int k = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.maxValue(events, k);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

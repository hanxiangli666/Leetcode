// Created by James at 2026/12/29 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/two-best-non-overlapping-events/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int maxTwoEvents(vector<vector<int>>& events) {
        // 按开始时间排序，依次作为「第二个活动」
        sort(events.begin(), events.end());
        // 小顶堆 {结束时间, 价值}：已经开始、但还没确认结束的活动
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> running;
        int bestEnded = 0;  // 已经结束的活动里最高的价值
        int ans = 0;
        for (auto& e : events) {
            // 结束时间必须严格早于这个活动的开始时间
            while (!running.empty() && running.top().first < e[0]) {
                bestEnded = max(bestEnded, running.top().second);
                running.pop();
            }
            ans = max(ans, bestEnded + e[2]);  // bestEnded 为 0 就是只参加一个
            running.push({e[1], e[2]});
        }
        return ans;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<int>> events = LeetCodeIO::deserialize<vector<vector<int>>>(cin);

		Solution obj;
		auto res = obj.maxTwoEvents(events);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

// Created by James at 2026/12/25 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/video-stitching/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int videoStitching(vector<vector<int>>& clips, int time) {
        // dp[t]：拼出 [0, t] 最少要几段；拼不出就是 INF。
        const int INF = 1e9;
        vector<int> dp(time + 1, INF);
        dp[0] = 0;
        for (int t = 1; t <= time; ++t) {
            for (auto& clip : clips) {
                // 用这一段盖住结尾 t，前面只要再拼出 [0, clip[0]]。
                if (clip[0] < t && t <= clip[1]) dp[t] = min(dp[t], dp[clip[0]] + 1);
            }
        }
        return dp[time] >= INF ? -1 : dp[time];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<int>> clips = LeetCodeIO::deserialize<vector<vector<int>>>(cin);
		int time = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.videoStitching(clips, time);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

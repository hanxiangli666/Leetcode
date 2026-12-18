// Created by James at 2026/12/18 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/reconstruct-itinerary/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // Hierholzer：边用掉就删，一个点没路可走时才把它放进答案（后序），最后反转
    unordered_map<string, priority_queue<string, vector<string>, greater<string>>> g;
    vector<string> res;

    void dfs(const string& u) {
        auto& pq = g[u];
        while (!pq.empty()) {
            string v = pq.top();
            pq.pop();
            dfs(v);
        }
        res.push_back(u);
    }

    vector<string> findItinerary(vector<vector<string>>& tickets) {
        for (auto& t : tickets) g[t[0]].push(t[1]);
        dfs("JFK");
        reverse(res.begin(), res.end());
        return res;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<string>> tickets = LeetCodeIO::deserialize<vector<vector<string>>>(cin);

		Solution obj;
		auto res = obj.findItinerary(tickets);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

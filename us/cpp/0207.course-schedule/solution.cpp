// Created by James at 2026/12/04 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/course-schedule/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// 拓扑排序（Kahn BFS）：每次取入度为 0 的课上掉，能上完全部课说明没有环。
class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> graph(numCourses);
        vector<int> indegree(numCourses, 0);
        for (auto& p : prerequisites) {
            graph[p[1]].push_back(p[0]);
            indegree[p[0]]++;
        }
        queue<int> q;
        for (int i = 0; i < numCourses; i++)
            if (indegree[i] == 0) q.push(i);
        int taken = 0;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            taken++;
            for (int v : graph[u])
                if (--indegree[v] == 0) q.push(v);
        }
        return taken == numCourses;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int numCourses = LeetCodeIO::deserialize<int>(cin);
		vector<vector<int>> prerequisites = LeetCodeIO::deserialize<vector<vector<int>>>(cin);

		Solution obj;
		auto res = obj.canFinish(numCourses, prerequisites);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

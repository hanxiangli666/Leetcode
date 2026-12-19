// Created by James at 2026/12/19 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/cracking-the-safe/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    unordered_set<string> seen;
    string ans;
    int k;
    // 每个 n-1 位串是一个点，添一位数字是一条边；走遍所有边 = 欧拉回路
    void dfs(const string& node) {
        for (int d = 0; d < k; d++) {
            string edge = node + char('0' + d);
            if (seen.count(edge)) continue;
            seen.insert(edge);
            dfs(edge.substr(1));
            ans += char('0' + d);  // 后序回填
        }
    }
public:
    string crackSafe(int n, int k) {
        this->k = k;
        string start(n - 1, '0');
        dfs(start);
        return ans + start;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);
		int k = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.crackSafe(n, k);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

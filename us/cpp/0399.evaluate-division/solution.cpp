// Created by James at 2026/12/19 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/evaluate-division/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    // 带权并查集：weight[x] = x / parent[x]
    unordered_map<string, string> parent;
    unordered_map<string, double> weight;
    string find(const string& x) {
        if (parent[x] == x) return x;
        string p = parent[x];
        string root = find(p);
        weight[x] *= weight[p];
        parent[x] = root;
        return root;
    }
    void add(const string& x) {
        if (!parent.count(x)) { parent[x] = x; weight[x] = 1.0; }
    }
public:
    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) {
        for (int i = 0; i < (int)equations.size(); i++) {
            const string& a = equations[i][0];
            const string& b = equations[i][1];
            add(a); add(b);
            string ra = find(a), rb = find(b);
            if (ra == rb) continue;
            // a = wa*ra, b = wb*rb, a = v*b  =>  ra = v*wb/wa * rb
            parent[ra] = rb;
            weight[ra] = values[i] * weight[b] / weight[a];
        }
        vector<double> res;
        for (auto& q : queries) {
            const string& a = q[0];
            const string& b = q[1];
            // 没出现过的变量一律未知，哪怕是 x/x
            if (!parent.count(a) || !parent.count(b)) { res.push_back(-1.0); continue; }
            if (find(a) != find(b)) { res.push_back(-1.0); continue; }
            res.push_back(weight[a] / weight[b]);
        }
        return res;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<string>> equations = LeetCodeIO::deserialize<vector<vector<string>>>(cin);
		vector<double> values = LeetCodeIO::deserialize<vector<double>>(cin);
		vector<vector<string>> queries = LeetCodeIO::deserialize<vector<vector<string>>>(cin);

		Solution obj;
		auto res = obj.calcEquation(equations, values, queries);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

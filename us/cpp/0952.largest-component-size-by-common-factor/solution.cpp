// Created by James at 2026/12/19 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/largest-component-size-by-common-factor/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    vector<int> parent, sz;
    int find(int x) {
        while (parent[x] != x) x = parent[x] = parent[parent[x]];
        return x;
    }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a; sz[a] += sz[b];
    }
public:
    int largestComponentSize(vector<int>& nums) {
        int mx = *max_element(nums.begin(), nums.end());
        parent.resize(mx + 1); sz.assign(mx + 1, 1);
        iota(parent.begin(), parent.end(), 0);
        // 每个数和它的每个质因数连在一起，共享质因数的数自然进同一组
        for (int x : nums) {
            int v = x;
            for (int f = 2; f * f <= v; f++) {
                if (v % f == 0) {
                    unite(x, f);
                    while (v % f == 0) v /= f;
                }
            }
            if (v > 1) unite(x, v);
        }
        unordered_map<int, int> cnt;
        int best = 0;
        for (int x : nums) best = max(best, ++cnt[find(x)]);
        return best;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.largestComponentSize(nums);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

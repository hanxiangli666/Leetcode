// Created by James at 2026/12/09 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/find-k-pairs-with-smallest-sums/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // Merge k sorted lists: row i is (nums1[i], nums2[0..]). Min-heap holds one frontier per row.
    vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k) {
        using T = tuple<int, int, int>;  // sum, i, j
        priority_queue<T, vector<T>, greater<T>> pq;
        int n1 = nums1.size(), n2 = nums2.size();
        for (int i = 0; i < n1 && i < k; i++) pq.emplace(nums1[i] + nums2[0], i, 0);
        vector<vector<int>> res;
        while (!pq.empty() && (int)res.size() < k) {
            auto [sum, i, j] = pq.top();
            pq.pop();
            res.push_back({nums1[i], nums2[j]});
            if (j + 1 < n2) pq.emplace(nums1[i] + nums2[j + 1], i, j + 1);
        }
        return res;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums1 = LeetCodeIO::deserialize<vector<int>>(cin);
		vector<int> nums2 = LeetCodeIO::deserialize<vector<int>>(cin);
		int k = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.kSmallestPairs(nums1, nums2, k);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

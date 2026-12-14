// Created by James at 2026/12/14 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/maximum-product-of-splitted-binary-tree/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    vector<long long> sums; // 每棵子树的节点和

    long long subtreeSum(TreeNode* node) {
        if (!node) return 0;
        long long sum = node->val + subtreeSum(node->left) + subtreeSum(node->right);
        sums.push_back(sum);
        return sum;
    }

public:
    int maxProduct(TreeNode* root) {
        long long total = subtreeSum(root);
        long long best = 0;
        for (long long sum : sums) best = max(best, sum * (total - sum));
        return best % 1000000007; // 先比出真正的最大值，最后才取模
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		TreeNode* root = LeetCodeIO::deserialize<TreeNode*>(cin);

		Solution obj;
		auto res = obj.maxProduct(root);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

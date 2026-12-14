// Created by James at 2026/12/14 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/maximum-sum-bst-in-binary-tree/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    struct Info {
        bool isBST;
        int minVal, maxVal, sum; // 整棵子树的最小值、最大值、节点和
    };
    int best = 0;

    Info dfs(TreeNode* node) {
        if (!node) return {true, INT_MAX, INT_MIN, 0};
        Info left = dfs(node->left);
        Info right = dfs(node->right);
        // 根必须大于左子树的最大值，小于右子树的最小值
        if (!left.isBST || !right.isBST || left.maxVal >= node->val || right.minVal <= node->val) {
            return {false, 0, 0, 0};
        }
        int sum = left.sum + right.sum + node->val;
        best = max(best, sum);
        return {true, min(left.minVal, node->val), max(right.maxVal, node->val), sum};
    }

public:
    int maxSumBST(TreeNode* root) {
        dfs(root);
        return best;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		TreeNode* root = LeetCodeIO::deserialize<TreeNode*>(cin);

		Solution obj;
		auto res = obj.maxSumBST(root);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

// Created by James at 2026/12/15 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/minimum-absolute-difference-in-bst/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    TreeNode* prev = nullptr;
    int best = INT_MAX;

    // 中序遍历得到升序序列，最小差一定出现在相邻两个值之间
    void inorder(TreeNode* node) {
        if (!node) return;
        inorder(node->left);
        if (prev) best = min(best, node->val - prev->val);
        prev = node;
        inorder(node->right);
    }

public:
    int getMinimumDifference(TreeNode* root) {
        inorder(root);
        return best;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		TreeNode* root = LeetCodeIO::deserialize<TreeNode*>(cin);

		Solution obj;
		auto res = obj.getMinimumDifference(root);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

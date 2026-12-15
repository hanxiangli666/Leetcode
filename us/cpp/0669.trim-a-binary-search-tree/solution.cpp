// Created by James at 2026/12/15 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/trim-a-binary-search-tree/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    TreeNode* trimBST(TreeNode* root, int low, int high) {
        if (!root) return nullptr;
        // 根太小：左子树全都更小，扔掉；但右子树里可能还有合格的
        if (root->val < low) return trimBST(root->right, low, high);
        // 根太大：右子树全都更大，扔掉；左子树里可能还有合格的
        if (root->val > high) return trimBST(root->left, low, high);
        root->left = trimBST(root->left, low, high);
        root->right = trimBST(root->right, low, high);
        return root;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		TreeNode* root = LeetCodeIO::deserialize<TreeNode*>(cin);
		int low = LeetCodeIO::deserialize<int>(cin);
		int high = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.trimBST(root, low, high);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

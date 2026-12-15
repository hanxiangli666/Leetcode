// Created by James at 2026/12/15 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/binary-search-tree-to-greater-sum-tree/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    int running = 0; // 已经走过的、比当前节点大的值之和

    // 反向中序：右 -> 根 -> 左，按从大到小的顺序累加
    void reverseInorder(TreeNode* node) {
        if (!node) return;
        reverseInorder(node->right);
        running += node->val;
        node->val = running;
        reverseInorder(node->left);
    }

public:
    TreeNode* bstToGst(TreeNode* root) {
        reverseInorder(root);
        return root;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		TreeNode* root = LeetCodeIO::deserialize<TreeNode*>(cin);

		Solution obj;
		auto res = obj.bstToGst(root);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

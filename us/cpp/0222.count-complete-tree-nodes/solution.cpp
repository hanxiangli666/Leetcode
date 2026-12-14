// Created by James at 2026/12/14 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/count-complete-tree-nodes/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    int leftDepth(TreeNode* node) {
        int depth = 0;
        for (; node; node = node->left) ++depth;
        return depth;
    }

public:
    // 每层只算一次深度、只走一边，总共 O(log^2 n)
    int countNodes(TreeNode* root) {
        int total = 0;
        while (root) {
            int left = leftDepth(root->left);
            int right = leftDepth(root->right);
            if (left == right) {
                total += 1 << left; // 左子树是满的：2^left - 1 个节点，再加上根
                root = root->right;
            } else {
                total += 1 << right; // 右子树是满的，再加上根
                root = root->left;
            }
        }
        return total;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		TreeNode* root = LeetCodeIO::deserialize<TreeNode*>(cin);

		Solution obj;
		auto res = obj.countNodes(root);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

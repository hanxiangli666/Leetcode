// Created by James at 2026/12/14 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/distribute-coins-in-binary-tree/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    int moves = 0;

    // 返回子树多出来的硬币数（负数表示缺），这些都要经过它与父节点之间的边
    int surplus(TreeNode* node) {
        if (!node) return 0;
        int left = surplus(node->left);
        int right = surplus(node->right);
        moves += abs(left) + abs(right);
        return left + right + node->val - 1;
    }

public:
    int distributeCoins(TreeNode* root) {
        surplus(root);
        return moves;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		TreeNode* root = LeetCodeIO::deserialize<TreeNode*>(cin);

		Solution obj;
		auto res = obj.distributeCoins(root);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

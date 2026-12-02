// Created by James at 2026/12/02 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/convert-bst-to-greater-tree/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    TreeNode* convertBST(TreeNode* root) {
        sum = 0;
        traverse(root);
        return root;
    }

private:
    int sum = 0;
    // 反向中序（右 -> 根 -> 左）：从大到小访问，sum 就是所有 >= 当前值的和
    void traverse(TreeNode* node) {
        if (!node) return;
        traverse(node->right);
        sum += node->val;
        node->val = sum;
        traverse(node->left);
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		TreeNode* root = LeetCodeIO::deserialize<TreeNode*>(cin);

		Solution obj;
		auto res = obj.convertBST(root);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

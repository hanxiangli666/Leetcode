// Created by James at 2026/12/15 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/construct-binary-search-tree-from-preorder-traversal/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    int pos = 0; // 前序数组里下一个要用的位置

    // 只接收值落在 (lower, upper) 之间的节点，超出范围就交给祖先
    TreeNode* build(const vector<int>& preorder, int lower, int upper) {
        if (pos == (int)preorder.size()) return nullptr;
        int val = preorder[pos];
        if (val < lower || val > upper) return nullptr;
        ++pos;
        TreeNode* node = new TreeNode(val);
        node->left = build(preorder, lower, val);
        node->right = build(preorder, val, upper);
        return node;
    }

public:
    TreeNode* bstFromPreorder(vector<int>& preorder) {
        return build(preorder, INT_MIN, INT_MAX);
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> preorder = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.bstFromPreorder(preorder);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

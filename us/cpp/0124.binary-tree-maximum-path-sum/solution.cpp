// Created by James at 2026/12/01 20:22
// leetgo: 1.5.2
// https://leetcode.com/problems/binary-tree-maximum-path-sum/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int maxPathSum(TreeNode* root) {
        gain(root);
        return best;
    }

private:
    int best = INT_MIN;  // 全是负数时答案也是负数，不能从 0 起步

    // 返回：从 node 往下走一条单边，能拿到的最大和（负的就不要）
    int gain(TreeNode* node) {
        if (!node) return 0;
        int l = max(0, gain(node->left));
        int r = max(0, gain(node->right));
        best = max(best, node->val + l + r);  // 后序位置：以 node 为拐点的整条路径
        return node->val + max(l, r);         // 往上只能交一条边
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		TreeNode* root = LeetCodeIO::deserialize<TreeNode*>(cin);

		Solution obj;
		auto res = obj.maxPathSum(root);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

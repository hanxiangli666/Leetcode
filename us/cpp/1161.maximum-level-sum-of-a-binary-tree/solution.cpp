// Created by James at 2026/12/15 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/maximum-level-sum-of-a-binary-tree/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int maxLevelSum(TreeNode* root) {
        queue<TreeNode*> frontier;
        frontier.push(root);
        int bestLevel = 1, level = 0;
        long long bestSum = LLONG_MIN; // 节点值可能是负数，不能从 0 开始
        while (!frontier.empty()) {
            ++level;
            long long sum = 0;
            for (int size = frontier.size(); size > 0; --size) { // 一次处理完一整层
                TreeNode* node = frontier.front();
                frontier.pop();
                sum += node->val;
                if (node->left) frontier.push(node->left);
                if (node->right) frontier.push(node->right);
            }
            if (sum > bestSum) { // 严格大于，相同时保留更小的层号
                bestSum = sum;
                bestLevel = level;
            }
        }
        return bestLevel;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		TreeNode* root = LeetCodeIO::deserialize<TreeNode*>(cin);

		Solution obj;
		auto res = obj.maxLevelSum(root);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

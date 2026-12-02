// Created by James at 2026/12/02 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/all-nodes-distance-k-in-binary-tree/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    vector<int> distanceK(TreeNode* root, TreeNode* target, int k) {
        // 记录每个节点的父节点，把树当成无向图
        unordered_map<TreeNode*, TreeNode*> parent;
        buildParent(root, nullptr, parent);

        // 从 target 出发 BFS，走到第 k 层就是答案
        queue<TreeNode*> q;
        unordered_set<TreeNode*> visited;
        q.push(target);
        visited.insert(target);
        int dist = 0;
        while (!q.empty()) {
            if (dist == k) break;
            int sz = q.size();
            for (int i = 0; i < sz; i++) {
                TreeNode* cur = q.front();
                q.pop();
                for (TreeNode* nxt : {cur->left, cur->right, parent[cur]}) {
                    if (nxt && !visited.count(nxt)) {
                        visited.insert(nxt);
                        q.push(nxt);
                    }
                }
            }
            dist++;
        }
        vector<int> res;
        while (!q.empty()) {
            res.push_back(q.front()->val);
            q.pop();
        }
        return res;
    }

private:
    void buildParent(TreeNode* node, TreeNode* par, unordered_map<TreeNode*, TreeNode*>& parent) {
        if (!node) return;
        parent[node] = par;
        buildParent(node->left, node, parent);
        buildParent(node->right, node, parent);
    }
};

// @lc code=end

// Warning: this is a manual question, the generated test code may be incorrect.
int main() {
	ios_base::sync_with_stdio(false);
	try {
		TreeNode* root = LeetCodeIO::deserialize<TreeNode*>(cin);
		int targetVal = LeetCodeIO::deserialize<int>(cin);
		// 本地测试：按值找到 target 节点
		function<TreeNode*(TreeNode*)> findNode = [&](TreeNode* n) -> TreeNode* {
			if (!n || n->val == targetVal) return n;
			TreeNode* l = findNode(n->left);
			return l ? l : findNode(n->right);
		};
		TreeNode* target = findNode(root);
		int k = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.distanceK(root, target, k);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

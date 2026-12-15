// Created by James at 2026/12/15 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/binary-search-tree-iterator/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class BSTIterator {
    stack<TreeNode*> path; // 栈顶就是下一个最小值

    void pushLeft(TreeNode* node) {
        for (; node; node = node->left) path.push(node);
    }

public:
    BSTIterator(TreeNode* root) {
        pushLeft(root);
    }

    int next() {
        TreeNode* node = path.top();
        path.pop();
        pushLeft(node->right); // 取走一个节点后，它右子树的最左一路就是后继
        return node->val;
    }

    bool hasNext() {
        return !path.empty();
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<BSTIterator> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "BSTIterator", [&](const vector<string> &method_params) {
				TreeNode* root = LeetCodeIO::deserialize<TreeNode*>(method_params, 0);
				obj = make_unique<BSTIterator>(root);
				output.push_back("null");
			} },
			{ "next", [&](const vector<string> &) {
				output.push_back(LeetCodeIO::serialize(obj->next()));
			} },
			{ "hasNext", [&](const vector<string> &) {
				output.push_back(LeetCodeIO::serialize(obj->hasNext()));
			} },
		};
		if (method_names.size() != params.size()) {
			throw LeetCodeIO::Error("method and parameter counts differ");
		}
		for (size_t i = 0; i < method_names.size(); ++i) {
			auto method_params = LeetCodeIO::split_array(params[i]);
			methods.at(method_names[i])(method_params);
		}
		cout << "\noutput: " << LeetCodeIO::join_array(output) << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

// Created by James at 2026/12/13 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/next-greater-node-in-linked-list/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// 链表先抄成数组；栈里存还没等到更大值的下标，来了更大的就逐个结算。
class Solution {
public:
    vector<int> nextLargerNodes(ListNode* head) {
        vector<int> vals;
        for (ListNode* p = head; p != nullptr; p = p->next) vals.push_back(p->val);
        vector<int> res(vals.size(), 0);
        vector<int> st;
        for (int i = 0; i < (int)vals.size(); i++) {
            while (!st.empty() && vals[st.back()] < vals[i]) {
                res[st.back()] = vals[i];
                st.pop_back();
            }
            st.push_back(i);
        }
        return res;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		ListNode* head = LeetCodeIO::deserialize<ListNode*>(cin);

		Solution obj;
		auto res = obj.nextLargerNodes(head);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

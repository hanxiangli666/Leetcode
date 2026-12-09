// Created by James at 2026/12/09 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/add-two-numbers-ii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // Push both lists onto stacks so digits pop from the lowest place,
    // then build the result by inserting each new digit at the head.
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        stack<int> s1, s2;
        for (ListNode* p = l1; p; p = p->next) s1.push(p->val);
        for (ListNode* p = l2; p; p = p->next) s2.push(p->val);
        ListNode* head = nullptr;
        int carry = 0;
        while (!s1.empty() || !s2.empty() || carry) {
            int sum = carry;
            if (!s1.empty()) { sum += s1.top(); s1.pop(); }
            if (!s2.empty()) { sum += s2.top(); s2.pop(); }
            carry = sum / 10;
            head = new ListNode(sum % 10, head);
        }
        return head;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		ListNode* l1 = LeetCodeIO::deserialize<ListNode*>(cin);
		ListNode* l2 = LeetCodeIO::deserialize<ListNode*>(cin);

		Solution obj;
		auto res = obj.addTwoNumbers(l1, l2);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}

// Created by James at 2026/12/17 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/design-skiplist/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Skiplist {
    static const int MAXL = 16;
    struct Node {
        int val;
        vector<Node*> next;
        Node(int v, int lv) : val(v), next(lv, nullptr) {}
    };
    Node* head = new Node(-1, MAXL);
    int level = 1;  // levels currently in use
    mt19937 rng{12345};
    int randomLevel() {
        int lv = 1;
        while (lv < MAXL && (rng() & 1)) lv++;  // each extra level with prob 1/2
        return lv;
    }
    // update[i] = last node on level i whose val < target
    void findPrev(int target, vector<Node*>& update) {
        Node* p = head;
        for (int i = level - 1; i >= 0; i--) {
            while (p->next[i] && p->next[i]->val < target) p = p->next[i];
            update[i] = p;
        }
    }
public:
    Skiplist() {}

    bool search(int target) {
        vector<Node*> update(MAXL, head);
        findPrev(target, update);
        Node* c = update[0]->next[0];
        return c && c->val == target;
    }

    void add(int num) {
        vector<Node*> update(MAXL, head);
        findPrev(num, update);
        int lv = randomLevel();
        level = max(level, lv);
        Node* node = new Node(num, lv);
        for (int i = 0; i < lv; i++) {
            node->next[i] = update[i]->next[i];
            update[i]->next[i] = node;
        }
    }

    bool erase(int num) {
        vector<Node*> update(MAXL, head);
        findPrev(num, update);
        Node* c = update[0]->next[0];
        if (!c || c->val != num) return false;
        for (int i = 0; i < level; i++) {
            if (update[i]->next[i] != c) break;
            update[i]->next[i] = c->next[i];
        }
        delete c;
        while (level > 1 && !head->next[level - 1]) level--;
        return true;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<Skiplist> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "Skiplist", [&](const vector<string> &) {
				obj = make_unique<Skiplist>();
				output.push_back("null");
			} },
			{ "search", [&](const vector<string> &method_params) {
				int target = LeetCodeIO::deserialize<int>(method_params, 0);
				output.push_back(LeetCodeIO::serialize(obj->search(target)));
			} },
			{ "add", [&](const vector<string> &method_params) {
				int num = LeetCodeIO::deserialize<int>(method_params, 0);
				obj->add(num);
				output.push_back("null");
			} },
			{ "erase", [&](const vector<string> &method_params) {
				int num = LeetCodeIO::deserialize<int>(method_params, 0);
				output.push_back(LeetCodeIO::serialize(obj->erase(num)));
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

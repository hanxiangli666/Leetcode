// Created by James at 2026/12/17 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/prefix-and-suffix-search/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class WordFilter {
    // trie over "suffix#word": a query becomes prefix lookup of "suff#pref"
    struct Node {
        int next[27];
        int idx = -1;  // largest word index passing this node
        Node() { memset(next, -1, sizeof next); }
    };
    vector<Node> t;
public:
    WordFilter(vector<string>& words) {
        t.emplace_back();
        for (int i = 0; i < (int)words.size(); i++) {
            const string& w = words[i];
            int n = w.size();
            for (int k = 0; k <= n; k++) {          // each suffix w[k..]
                string key = w.substr(k) + '{' + w;  // '{' is 'z'+1, used as separator
                int p = 0;
                t[p].idx = i;
                for (char c : key) {
                    int ci = c - 'a';
                    if (t[p].next[ci] == -1) {
                        t[p].next[ci] = t.size();
                        t.emplace_back();
                    }
                    p = t[p].next[ci];
                    t[p].idx = i;
                }
            }
        }
    }

    int f(string pref, string suff) {
        string key = suff + '{' + pref;
        int p = 0;
        for (char c : key) {
            p = t[p].next[c - 'a'];
            if (p == -1) return -1;
        }
        return t[p].idx;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<WordFilter> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "WordFilter", [&](const vector<string> &method_params) {
				vector<string> words = LeetCodeIO::deserialize<vector<string>>(method_params, 0);
				obj = make_unique<WordFilter>(words);
				output.push_back("null");
			} },
			{ "f", [&](const vector<string> &method_params) {
				string pref = LeetCodeIO::deserialize<string>(method_params, 0);
				string suff = LeetCodeIO::deserialize<string>(method_params, 1);
				output.push_back(LeetCodeIO::serialize(obj->f(pref, suff)));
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

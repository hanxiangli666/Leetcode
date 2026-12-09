// Created by James at 2026/12/09 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/design-twitter/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Twitter {
public:
    Twitter() {}

    void postTweet(int userId, int tweetId) {
        tweets[userId].push_back({timestamp++, tweetId});
    }

    // Merge each followee's tweet list (newest at the back) with a max-heap, take 10
    vector<int> getNewsFeed(int userId) {
        using T = tuple<int, int, int>;  // time, user, index into that user's list
        priority_queue<T> pq;
        auto addUser = [&](int u) {
            auto it = tweets.find(u);
            if (it != tweets.end() && !it->second.empty()) {
                int idx = it->second.size() - 1;
                pq.emplace(it->second[idx].first, u, idx);
            }
        };
        addUser(userId);
        for (int f : following[userId]) {
            if (f != userId) addUser(f);
        }
        vector<int> res;
        while (!pq.empty() && res.size() < 10) {
            auto [t, u, idx] = pq.top();
            pq.pop();
            res.push_back(tweets[u][idx].second);
            if (idx > 0) pq.emplace(tweets[u][idx - 1].first, u, idx - 1);
        }
        return res;
    }

    void follow(int followerId, int followeeId) {
        following[followerId].insert(followeeId);
    }

    void unfollow(int followerId, int followeeId) {
        following[followerId].erase(followeeId);
    }

private:
    int timestamp = 0;
    unordered_map<int, vector<pair<int, int>>> tweets;  // user -> (time, tweetId)
    unordered_map<int, unordered_set<int>> following;
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<Twitter> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "Twitter", [&](const vector<string> &) {
				obj = make_unique<Twitter>();
				output.push_back("null");
			} },
			{ "postTweet", [&](const vector<string> &method_params) {
				int userId = LeetCodeIO::deserialize<int>(method_params, 0);
				int tweetId = LeetCodeIO::deserialize<int>(method_params, 1);
				obj->postTweet(userId, tweetId);
				output.push_back("null");
			} },
			{ "getNewsFeed", [&](const vector<string> &method_params) {
				int userId = LeetCodeIO::deserialize<int>(method_params, 0);
				output.push_back(LeetCodeIO::serialize(obj->getNewsFeed(userId)));
			} },
			{ "follow", [&](const vector<string> &method_params) {
				int followerId = LeetCodeIO::deserialize<int>(method_params, 0);
				int followeeId = LeetCodeIO::deserialize<int>(method_params, 1);
				obj->follow(followerId, followeeId);
				output.push_back("null");
			} },
			{ "unfollow", [&](const vector<string> &method_params) {
				int followerId = LeetCodeIO::deserialize<int>(method_params, 0);
				int followeeId = LeetCodeIO::deserialize<int>(method_params, 1);
				obj->unfollow(followerId, followeeId);
				output.push_back("null");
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

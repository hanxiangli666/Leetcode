// Created by James at 2026/12/03 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/flatten-nested-list-iterator/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// 本地用的 NestedInteger 实现（LeetCode 提交时由平台提供，不在 code 区内）。
class NestedInteger {
public:
    NestedInteger(int value) : integer(true), value(value) {}
    NestedInteger(vector<NestedInteger> list) : integer(false), value(0), list(std::move(list)) {}
    bool isInteger() const { return integer; }
    int getInteger() const { return value; }
    const vector<NestedInteger> &getList() const { return list; }

private:
    bool integer;
    int value;
    vector<NestedInteger> list;
};

// @lc code=begin

// 栈里放“还没展开的元素”（倒序压入）；hasNext 负责把栈顶的列表不断拆开，
// 直到栈顶是整数或栈为空。这样能正确跳过 [] 这类空列表，而且是惰性展开。
class NestedIterator {
public:
    NestedIterator(vector<NestedInteger> &nestedList) {
        pushReversed(nestedList);
    }

    int next() {
        hasNext();
        int value = stack.back()->getInteger();
        stack.pop_back();
        return value;
    }

    bool hasNext() {
        while (!stack.empty() && !stack.back()->isInteger()) {
            const NestedInteger *top = stack.back();
            stack.pop_back();
            pushReversed(top->getList());
        }
        return !stack.empty();
    }

private:
    vector<const NestedInteger *> stack;

    void pushReversed(const vector<NestedInteger> &list) {
        for (int i = (int)list.size() - 1; i >= 0; i--) stack.push_back(&list[i]);
    }
};

// @lc code=end

// 本地入口：手写解析嵌套列表，然后按 while (hasNext()) next() 收集输出。
static vector<NestedInteger> parseList(const string &text, size_t &pos) {
    vector<NestedInteger> result;
    ++pos;  // 跳过 '['
    while (pos < text.size() && text[pos] != ']') {
        if (text[pos] == ',' || isspace(static_cast<unsigned char>(text[pos]))) {
            ++pos;
        } else if (text[pos] == '[') {
            result.emplace_back(parseList(text, pos));
        } else {
            size_t used = 0;
            int value = stoi(text.substr(pos), &used);
            result.emplace_back(value);
            pos += used;
        }
    }
    ++pos;  // 跳过 ']'
    return result;
}

int main() {
    string line;
    getline(cin, line);
    size_t pos = line.find('[');
    vector<NestedInteger> nestedList = parseList(line, pos);
    NestedIterator it(nestedList);
    vector<int> output;
    while (it.hasNext()) output.push_back(it.next());
    stringstream out_stream;
    LeetCodeIO::print(out_stream, output);
    cout << "\noutput: " << out_stream.rdbuf() << '\n';
    return 0;
}

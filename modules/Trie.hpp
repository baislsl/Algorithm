#ifndef TRIE_HPP
#define TRIE_HPP

#include <bits/stdc++.h>

/*
字典树（Trie）

适合反复插入、删除单词，统计完整单词或某个前缀出现的次数。仅支持
小写英文字母 a 到 z，允许空串和重复单词，重复插入的每一份都计数。

从根出发，每读入一个字符就沿对应的边向下走，相同前缀共用一条路径。
节点的 pass 表示经过该节点的单词数，end 表示恰好在此结束的单词数。
根的 pass 等于词典中单词总数。删除前先确认单词存在，再沿路径减计数，
保留节点供以后复用。节点下标 0 是根，子节点数组中的 0 表示没有这条边。
长度为 L 的字符串每次操作 O(L)，累计创建 P 个节点时空间 O(26P)。

示例 1  区分完整单词和前缀
    Trie trie;
    trie.insert("apple");
    trie.insert("apply");
    assert(trie.count("app") == 0);
    assert(trie.countPrefix("app") == 2);
    assert(trie.countPrefix("apple") == 1);

示例 2  重复插入和按次删除
    Trie trie;
    trie.insert("cat");
    trie.insert("cat");
    trie.insert("car");
    bool removed = trie.erase("cat");
    assert(removed && trie.count("cat") == 1);
    assert(trie.countPrefix("ca") == 2 && trie.countPrefix("") == 2);
    assert(!trie.erase("ca"));  // 只有前缀，没有这个单词
*/
class Trie {
private:
    struct Node {
        int next[26] = {};
        int pass = 0;
        int end = 0;
    };
    std::vector<Node> nodes;

    int find(const std::string &s) const {
        int u = 0;
        for (char c: s) {
            assert('a' <= c && c <= 'z');
            u = nodes[u].next[c - 'a'];
            if (u == 0) return -1;
        }
        return u;
    }

public:
    Trie() : nodes(1) {
    }

    void insert(const std::string &word) {
        int u = 0;
        ++nodes[u].pass;
        for (char c: word) {
            assert('a' <= c && c <= 'z');
            int idx = c - 'a';
            if (nodes[u].next[idx] == 0) {
                nodes[u].next[idx] = nodes.size();
                nodes.emplace_back();
            }
            u = nodes[u].next[idx];
            ++nodes[u].pass;
        }
        ++nodes[u].end;
    }

    int count(const std::string &word) const {
        int u = find(word);
        return u == -1 ? 0 : nodes[u].end;
    }

    int countPrefix(const std::string &prefix) const {
        int u = find(prefix);
        return u == -1 ? 0 : nodes[u].pass;
    }

    // 删除一次，单词不存在时返回 false。
    bool erase(const std::string &word) {
        if (!count(word)) return false;
        int u = 0;
        --nodes[u].pass;
        for (char c: word) {
            u = nodes[u].next[c - 'a'];
            --nodes[u].pass;
        }
        --nodes[u].end;
        return true;
    }
};

#endif //TRIE_HPP

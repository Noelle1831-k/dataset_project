#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdio>
#include <string>
#include <vector>

using namespace std;

const long long INT_LIMIT = 1000000000LL;

struct Item {
    string id;
    string medium;
    string culture;
    int year;
    int score;
};

struct Store {
    vector<Item> items;

    int size() const;
    bool has(const string &wid) const;
    Item *get(const string &wid);
    void put(const Item &rec);
    bool remove(const string &wid);
    vector<Item> ordered() const;
    int cultureCount() const;
};

struct HistEntry {
    int op;
    string id;
    int old;
    Item rec;
};

struct History {
    vector<HistEntry> stack;

    void record(const HistEntry &entry);
    int depth() const;
    vector<string> undo(Store &st);
};

vector<string> tokenize(const string &line);
bool parseInteger(const string &tok, int &out);
bool isWord(const string &tok, size_t maxlen);
bool isMedium(const string &tok);
bool isStar(const string &tok);
bool validYear(int v);
bool validScore(int v);

vector<string> cmdAdd(Store &st, History &hist, const vector<string> &args);
vector<string> cmdUpdate(Store &st, History &hist, const vector<string> &args);
vector<string> cmdDelete(Store &st, History &hist, const vector<string> &args);

vector<Item> filterItems(Store &st, const string &medium, const string &culture);
vector<string> renderList(const vector<Item> &rows);

vector<Item> rankItems(Store &st, const string &medium);
vector<Item> topK(Store &st, const string &medium, int k);
vector<string> renderRank(const vector<Item> &rows);

vector<string> summarize(Store &st);

vector<string> dispatch(Store &st, History &hist, const vector<string> &argv);

#endif

#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct Entry {
    int eid;
    string kind;
    string category;
    int amount;
    bool hasNote;
    string note;
};

struct Snapshot {
    vector<Entry> entries;
    int limit;
    int nextId;
};

struct Store {
    vector<Entry> entries;
    int limit;
    int nextId;
};

struct History {
    size_t capacity;
    vector<Snapshot> frames;
};

class CmdError : public exception {
public:
    string code;
    explicit CmdError(const string &value) : code(value) {}
};

bool isDigitChar(char ch);
bool parseIntToken(const string &token, int &value);
bool parsePositiveToken(const string &token, int &value, string &code);
bool parseWordToken(const string &token, string &value);
vector<string> splitLine(const string &raw);

void storeInit(Store &store);
Entry *storeFindMutable(Store &store, int eid);
int storeFindIndex(const Store &store, int eid);
Entry storeInsert(Store &store, const string &kind, const string &category, int amount, bool hasNote, const string &note);
bool storeRemoveAt(Store &store, int index);
Snapshot storeSnapshot(const Store &store);
void storeRestore(Store &store, const Snapshot &snap);

void historyInit(History &hist);
void historyPush(History &hist, const Snapshot &snap);
bool historyPop(History &hist, Snapshot &out);
size_t historyDepth(const History &hist);

string mutateAdd(Store &store, History &hist, const string &kind, const string &category, int amount, bool hasNote, const string &note);
string mutateUpdate(Store &store, History &hist, int eid, int amount);
string mutateDelete(Store &store, History &hist, int eid);
string mutateLimit(Store &store, History &hist, int limit);
string mutateUndo(Store &store, History &hist);

vector<string> listLines(const Store &store, const string *category);
int queryTotal(const Store &store, const string *category);
vector<int> idsAscending(const Store &store);

vector<string> topK(const Store &store, int k);
pair<string, int> bestCategory(const Store &store);

int totalOfKind(const Store &store, const string &kind);
vector<int> expenseAmounts(const Store &store);
int meanExpense(const vector<int> &values);
int medianExpense(const vector<int> &values);
string budgetStatus(int expense, int limit);
vector<string> statsLines(const Store &store, const pair<string, int> &best);
string balanceLine(const Store &store);

#endif

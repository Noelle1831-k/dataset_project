#ifndef SECUREPORT_APP_HPP
#define SECUREPORT_APP_HPP

#include <algorithm>
#include <cctype>
#include <climits>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using std::string;
using std::vector;

namespace limits {
const int MAX_PORTS = 64;
const long long MAX_SCORE = 1000;
const long long MAX_BYTES = 1000000;
const int PORT_MIN = 1;
const int PORT_MAX = 65535;
const int MAX_TOP = 64;
const int MAX_HISTORY = 512;
const int OUTLIER_SLOPE = 5;
const int OUTLIER_BASE = 3;
}

struct Port {
    string id;
    long long port;
    string proto;
    string action;
    long long score;
    long long hits;
    long long accepted;
    long long denied;
    long long bytes;
};

struct JournalEntry {
    string kind;
    string id;
    Port snapshot;
};

struct Registry {
    vector<Port> ports;
    int capacity;
};

struct Journal {
    vector<JournalEntry> entries;
};

namespace parser {
vector<string> tokenize(const string &line);
bool isDigit(char ch);
bool isAlnum(char ch);
bool parseInt(const string &text, long long &out);
bool validId(const string &text);
bool validProto(const string &text);
bool validAction(const string &text);
bool validVerdict(const string &text);
bool isField(const string &text);
bool inBounds(long long value, long long low, long long high);
bool portInRange(long long value);
bool scoreInRange(long long value);
bool bytesInRange(long long value);
}

namespace store {
Port newPort(const string &id, long long port, const string &proto,
             const string &action, long long score);
Registry newRegistry();
size_t countPorts(const Registry &reg);
bool isFull(const Registry &reg);
Port *findById(Registry &reg, const string &id);
Port *findByBinding(Registry &reg, long long port, const string &proto);
int indexOf(const Registry &reg, const string &id);
void insertPort(Registry &reg, const Port &item);
bool removePort(Registry &reg, const string &id, Port &removed);
bool replacePort(Registry &reg, const string &id, const Port &snapshot);
const vector<Port> &allPorts(const Registry &reg);
}

namespace mutations {
vector<string> addPort(Registry &reg, Journal &journal, const vector<string> &args);
vector<string> updatePort(Registry &reg, Journal &journal, const vector<string> &args);
vector<string> deletePort(Registry &reg, Journal &journal, const vector<string> &args);
vector<string> connect(Registry &reg, Journal &journal, const vector<string> &args);
}

namespace history {
Journal newJournal();
void push(Journal &journal, const string &kind, const string &id, const Port &snapshot);
size_t depth(const Journal &journal);
vector<string> undo(Registry &reg, Journal &journal);
}

namespace query {
vector<Port> ordered(const Registry &reg);
bool matches(const Port &item, const string &action);
string formatRecord(const Port &item);
vector<string> listPorts(const Registry &reg, const vector<string> &args);
vector<string> rangeScan(const Registry &reg, const vector<string> &args);
}

namespace ranking {
vector<Port> ranked(const Registry &reg);
string formatRank(size_t position, const Port &item);
vector<string> topPorts(const Registry &reg, const vector<string> &args);
}

namespace analytics {
vector<long long> totals(const Registry &reg);
long long meanScore(const Registry &reg);
long long medianScore(const Registry &reg);
size_t outlierCount(const Registry &reg, long long mean);
vector<string> stats(const Registry &reg);
}

namespace app {
string upperCopy(const string &text);
vector<string> dispatch(Registry &reg, Journal &journal, const vector<string> &tokens);
int run();
}

#endif

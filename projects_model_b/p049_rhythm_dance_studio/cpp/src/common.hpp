#pragma once
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;
using std::string;
using std::vector;

enum class Status { Ok, BadArg, NotFound, Empty };
constexpr int MAX_CLASSES = 200;
constexpr int JOURNAL_DEPTH = 256;

struct DanceClass {
  string cid;
  string style;
  i64 level = 0;
  i64 fee = 0;
  i64 enrolled = 0;
  i64 rating = 0;
  i64 score() const;
  string status() const;
};

struct Decoded {
  bool ok = false;
  string code;
  string cmd;
  vector<string> args;
};

struct Bounds {
  i64 low;
  i64 high;
};

string upperAscii(const string& text);
vector<string> splitLine(const string& raw);
bool isDigits(const string& token);
bool parseInteger(const string& token, i64 low, i64 high, i64& value, string& code);
bool validId(const string& token);
Decoded decode(const vector<string>& tokens);

DanceClass makeClass(const string& cid, const string& style, i64 level, i64 fee);
bool styleOk(const string& style);
bool fieldOk(const string& field);
Bounds boundsFor(const string& field);

struct Registry {
  std::unordered_map<string, DanceClass> items;
  int count() const;
  bool contains(const string& cid) const;
  DanceClass* find(const string& cid);
  bool insert(const DanceClass& item);
  bool remove(const string& cid, DanceClass& out);
  vector<DanceClass> ordered() const;
  std::map<string, DanceClass> snapshot() const;
  void restore(const std::map<string, DanceClass>& snap);
};

struct Journal {
  std::deque<std::map<string, DanceClass>> records;
  size_t depth() const;
  void push(const std::map<string, DanceClass>& snap);
  bool rewind(i64 steps, std::map<string, DanceClass>& out);
};

struct Stats {
  i64 n = 0;
  i64 enrolled = 0;
  i64 meanFee = 0;
  i64 medianFee = 0;
  i64 p95Fee = 0;
  i64 outliers = 0;
  i64 scoreTotal = 0;
  i64 hot = 0;
};

vector<DanceClass> filterClasses(const vector<DanceClass>& items, const string& style,
                                 i64 minLevel, i64 maxFee);
vector<DanceClass> leaderboard(const vector<DanceClass>& items, int top);
Stats analyze(const vector<DanceClass>& items);
string formatClass(const DanceClass& item);
string formatRank(int pos, const DanceClass& item);
string formatReport(const Stats& stats);

struct Engine {
  Registry registry;
  Journal journal;
  i64 version = 0;
  vector<string> commit(const DanceClass& item);
  vector<string> registerClass(const vector<string>& args);
  vector<string> update(const vector<string>& args);
  vector<string> removeClass(const vector<string>& args);
  vector<string> rollback(const vector<string>& args);
  vector<string> filterCmd(const vector<string>& args);
  vector<string> leaderboardCmd(const vector<string>& args);
  vector<string> report(const vector<string>& args);
};
namespace ops {
vector<string> dispatch(Engine& engine, const string& cmd, const vector<string>& args);
}  // namespace ops

}  // namespace engine

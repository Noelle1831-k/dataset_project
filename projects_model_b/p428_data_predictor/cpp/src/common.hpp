#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using std::string;
using std::vector;

constexpr int kMaxDatasets = 32;
constexpr int kMaxRows = 300;
constexpr int kMinK = 1;
constexpr int kMaxK = 15;
constexpr int kMaxFeatures = 8;

enum class Status { Ok, BadArg, NotFound, Empty, Exists, Limit, Syntax, State };

struct Row {
  vector<i64> feats;
  i64 label = 0;
  int index = 0;
};

struct Dataset {
  string ident;
  string target;
  int k = 0;
  vector<Row> rows;
  bool trained = false;
  i64 maeBp = 0;
  int exact = 0;
  bool hasEval = false;
};

struct Neighbor {
  i64 dist = 0;
  i64 label = 0;
  int index = 0;
};

vector<string> tokenize(const string &line);
bool splitPairs(const vector<string> &tokens, vector<std::pair<string, string>> &out);
bool parseIntStrict(const string &text, i64 low, i64 high, i64 &out);
bool validIdent(const string &text, std::size_t limit);
bool parseRow(const string &text, vector<i64> &out);
bool hasExactKeys(const vector<std::pair<string, string>> &pairs, const vector<string> &required);
string valueOf(const vector<std::pair<string, string>> &pairs, const string &key);

Dataset buildDataset(const string &ident, const string &target, int k);
int widthOf(const Dataset &dataset);
void invalidate(Dataset &dataset);
i64 roundHalfAway(i64 numerator, i64 denominator);
Status checkNewDataset(bool argsOk, bool exists, int count);
Status checkNewRow(const Dataset &dataset, bool rowOk, bool labelOk, std::size_t width);
void adoptDataset(Dataset &target, const Dataset &snapshot);
string errLine(Status status);

struct Registry {
  std::map<string, Dataset> items;
  i64 totalAdds = 0;

  bool has(const string &ident) const;
  Dataset *find(const string &ident);
  const Dataset *find(const string &ident) const;
  void put(const Dataset &dataset);
  int size() const;
  vector<string> ids() const;
  vector<Dataset *> evaluated();
  void noteAdd(i64 rows);
  i64 totalRows() const;
};

struct Entry {
  string ident;
  string action;
  Dataset snapshot;
  i64 rows = 0;
};

struct Journal {
  vector<Entry> entries;
  void push(const string &ident, const string &action, const Dataset &dataset);
  bool pop(const string &ident, Entry &out);
  int depth(const string &ident) const;
  int total() const;
};

i64 manhattan(const vector<i64> &feats, const Row &row);
vector<Neighbor> rankNeighbors(const vector<i64> &feats, const vector<Row> &rows,
                               int limit, int excludeIndex);
vector<Dataset *> byErrorThenId(vector<Dataset *> datasets);

i64 predictValue(const vector<Neighbor> &neighbors);
i64 maeBasisPoints(i64 totalError, int samples);
i64 totalDistance(const vector<Neighbor> &neighbors);
string formatRank(int position, const Dataset &dataset);
string formatSummary(int datasets, int evaluated);

class OperationEngine {
 public:
  OperationEngine(Registry &registry, Journal &journal);

  vector<string> create(const string &ident, const string &target, int k);
  vector<string> add(const string &ident, bool rowOk, const vector<i64> &feats,
                     bool labelOk, i64 label);
  vector<string> train(const string &ident);
  vector<string> predict(const string &ident, bool rowOk, const vector<i64> &feats);
  vector<string> evaluate(const string &ident);
  vector<string> undo(const string &ident);
  vector<string> report();

 private:
  Registry &registry_;
  Journal &journal_;
};

}  // namespace engine

#endif

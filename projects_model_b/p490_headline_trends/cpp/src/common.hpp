#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok = 0, BadArg, NotFound, Empty, DupId, Syntax, UnknownCmd };

const char *statusCode(Status status);
const std::vector<std::string> &categoryList();
const std::vector<std::string> &sentOpList();
const std::vector<std::string> &orderList();

constexpr i64 SENT_MIN = -100;
constexpr i64 SENT_MAX = 100;
constexpr i64 READS_MAX = 1000000;
constexpr i64 SHARES_MAX = 1000000;
constexpr i64 MINHEAT_MAX = 1000000000;
constexpr i64 LIMIT_MAX = 200;
constexpr i64 K_MAX = 50;
constexpr i64 ALERT_THRESHOLD = 500000;

struct Article {
  std::string hid;
  std::string cat;
  i64 sent = 0;
  i64 reads = 0;
  i64 shares = 0;
  i64 heat() const;
  void restore(const Article &snap);
  std::string row() const;
};

struct RawField {
  std::string key;
  std::string value;
  bool hasValue = false;
};

using RawList = std::vector<RawField>;
using FieldMap = std::map<std::string, std::string>;

bool hasField(const FieldMap &fields, const std::string &key);
bool validId(const std::string &hid);
bool validBounds(i64 sent, i64 reads, i64 shares);
Status buildArticle(const std::string &hid, const std::string &cat, i64 sent,
                    i64 reads, i64 shares, Article &out);

void lexTokenize(const std::string &line, std::string &verb, RawList &raw);
Status lexCollect(const RawList &raw, FieldMap &out);
Status lexInt(const std::string &raw, i64 &value);
Status lexBounded(const std::string &raw, i64 low, i64 high, i64 &value);
Status lexCategory(const std::string &raw, std::string &out);
Status lexChoice(const std::string &raw, const std::vector<std::string> &allowed,
                 std::string &out);
Status lexRequire(const FieldMap &fields, const std::vector<std::string> &keys);

class Registry {
 public:
  bool add(const Article &article);
  void forceAdd(const Article &article);
  const Article *find(const std::string &hid) const;
  Article *findMutable(const std::string &hid);
  bool contains(const std::string &hid) const;
  bool erase(const std::string &hid);
  std::vector<Article> all() const;
  std::size_t size() const;
  std::vector<Article> byCategory(const std::string &cat, bool useFilter) const;
  i64 heatTotal(const std::vector<Article> &pool) const;
  i64 readTotal() const;
  const std::map<std::string, i64> &census() const;

 private:
  std::map<std::string, Article> items_;
  std::map<std::string, i64> census_;
  i64 totalRegistered_ = 0;
  i64 totalRemoved_ = 0;
};

struct JournalEntry {
  std::string kind;
  std::string hid;
  Article before;
};

class Journal {
 public:
  static constexpr std::size_t CAP = 64;
  void recordRegister(const Article &article);
  void recordUpdate(const Article &article, const Article &before);
  void recordRemove(const Article &article);
  std::size_t depth() const;
  bool empty() const;
  bool pop(JournalEntry &out);
  void clear();
  Status replayHint(i64 n) const;

 private:
  void push(const JournalEntry &entry);
  std::deque<JournalEntry> entries_;
};

class OperationEngine {
 public:
  OperationEngine(Registry &registry, Journal &journal);
  std::vector<std::string> registerCmd(const FieldMap &fields);
  std::vector<std::string> updateCmd(const FieldMap &fields);
  std::vector<std::string> removeCmd(const FieldMap &fields);
  std::vector<std::string> rollbackCmd(const FieldMap &fields);

 private:
  void undo(const JournalEntry &entry);
  std::vector<std::string> alerts(const Article &article) const;
  Registry &registry_;
  Journal &journal_;
};

std::vector<Article> srchSort(std::vector<Article> pool, const std::string &order);

class SearchEngine {
 public:
  explicit SearchEngine(Registry &registry);
  std::vector<std::string> filterCmd(const FieldMap &fields) const;
  std::vector<std::string> leaderboardCmd(const FieldMap &fields) const;

 private:
  Registry &registry_;
};

class MetricsCalculator {
 public:
  explicit MetricsCalculator(Registry &registry);
  std::vector<std::string> reportCmd(const FieldMap &fields) const;
  std::vector<std::string> inspectCmd(const FieldMap &fields) const;

 private:
  Registry &registry_;
};

}  // namespace engine

#endif

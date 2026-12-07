#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <exception>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, Syntax, BadArg, Exists, NotFound, Empty };

struct CliError {
  Status status;
};

struct Document {
  std::string id;
  std::string kind;
  std::string style;
  i64 words = 0;
  i64 tables = 0;
  i64 images = 0;
  i64 created = 0;
  i64 updated = 0;
};

struct Registry {
  std::unordered_map<std::string, Document> docs;
  i64 version = 0;

  bool exists(const std::string &id) const;
  const Document *find(const std::string &id) const;
  void insert(const Document &doc);
  void remove(const std::string &id);
  std::size_t size() const;
  std::vector<Document> all() const;
  i64 bump();
  std::string snapshot() const;
  void restore(i64 nextVersion,
               const std::unordered_map<std::string, Document> &nextDocs);
};

struct ReplayResult {
  std::size_t applied = 0;
  i64 version = 0;
  std::unordered_map<std::string, Document> docs;
};

struct Journal {
  std::vector<std::string> entries;

  void record(const std::string &snapshot);
  std::size_t depth() const;
  bool replay(std::size_t steps, ReplayResult &out);
};

struct Outcome {
  std::vector<std::string> lines;
  bool stop = false;
};

bool validKind(const std::string &kind);
bool validStyle(const std::string &style);
i64 docScore(const Document &doc);
bool needsAlert(const Document &doc);
std::string encodeSnapshot(i64 version, const std::vector<Document> &docs);
ReplayResult decodeSnapshot(const std::string &text);

std::vector<std::string> splitLine(const std::string &line);
std::string toUpper(const std::string &text);
std::unordered_map<std::string, std::string> parsePairs(
    const std::vector<std::string> &tokens,
    const std::vector<std::string> &allowed);
i64 parseIntStrict(const std::string &raw, i64 low, i64 high);
std::string parseId(const std::string &raw);
std::string requireKey(const std::unordered_map<std::string, std::string> &pairs,
                       const std::string &key);

class OperationEngine {
 public:
  OperationEngine(Registry &registry, Journal &journal);
  std::vector<std::string> dispatch(const std::string &command,
                                    const std::vector<std::string> &args);

 private:
  std::vector<std::string> create(const std::vector<std::string> &args);
  std::vector<std::string> update(const std::vector<std::string> &args);
  std::vector<std::string> remove(const std::vector<std::string> &args);
  std::vector<std::string> rollback(const std::vector<std::string> &args);

  Registry &registry_;
  Journal &journal_;
};

std::vector<std::string> applyFilter(const Registry &registry,
                                     const std::vector<std::string> &args);
std::vector<std::string> applyRank(const Registry &registry,
                                   const std::vector<std::string> &args);
std::vector<std::string> applyReport(const Registry &registry);
std::vector<std::string> applyInspect(const Registry &registry,
                                      const std::vector<std::string> &args);

}  // namespace engine

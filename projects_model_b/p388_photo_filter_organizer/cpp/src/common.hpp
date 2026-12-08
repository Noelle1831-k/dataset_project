#pragma once

// Shared declarations for the photo filter organizer engine.

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Fields = std::map<std::string, std::string>;

// Protocol failure carrying the exact ERR code that must be printed.
struct Error {
  std::string code;
  explicit Error(const std::string &value) : code(value) {}
};

enum class Status { Ok, BadArg, NotFound, Empty };

// One photo filter record with mutable organizational metadata.
struct Filter {
  std::string id;
  std::string name;
  std::string category;
  std::string style;
  i64 rating = 0;
  i64 uses = 0;
  std::vector<std::string> tags;

  Filter() = default;
  Filter(const std::string &ident, const std::string &label,
         const std::string &group, const std::string &look, i64 score,
         const std::vector<std::string> &labels, i64 applied);

  std::string tag_text() const;
  std::string category_text() const;
  std::string to_row() const;
};

// A decoded command line: uppercase verb plus raw key/value fields.
struct Line {
  std::string verb;
  Fields fields;
};

const std::vector<std::string> &style_names();

std::vector<std::string> lex_split_words(const std::string &line);
Line lex_parse_line(const std::string &line);
i64 lex_int(const std::string &raw, i64 lo, i64 hi);
std::string lex_text(const std::string &raw, bool allow_dash);
std::string lex_style(const std::string &raw);
std::vector<std::string> lex_tags(const std::string &raw);

Filter dom_build(const Fields &fields);
Filter dom_clone(const Filter &filter);
i64 dom_rating(const std::string &raw);
i64 dom_uses(const std::string &raw);
bool dom_is_id(const std::string &raw);

class Registry {
 public:
  bool has(const std::string &ident) const;
  const Filter *get(const std::string &ident) const;
  std::size_t size() const;
  void insert(const Filter &record);
  void replace(const Filter &record);
  bool remove(const std::string &ident);
  void restore(const std::string &ident, const Filter *previous);
  std::vector<Filter> values() const;
  std::vector<std::pair<std::string, i64>> category_counts() const;
  std::vector<std::pair<std::string, i64>> style_counts() const;

 private:
  std::vector<std::string> order_;
  std::unordered_map<std::string, Filter> items_;
  i64 registrations_ = 0;
  i64 updates_ = 0;
  i64 removals_ = 0;
};

class Journal {
 public:
  void record(const std::string &ident, const Filter *previous);
  i64 depth() const;
  i64 replay(Registry &registry, i64 steps);

 private:
  struct Entry {
    std::string ident;
    bool had = false;
    Filter previous;
  };
  std::vector<Entry> entries_;
};

std::vector<std::string> ops_register(Registry &registry, Journal &journal,
                                      const Fields &fields);
std::vector<std::string> ops_update(Registry &registry, Journal &journal,
                                    const Fields &fields);
std::vector<std::string> ops_remove(Registry &registry, Journal &journal,
                                    const Fields &fields);
std::vector<std::string> ops_rollback(Registry &registry, Journal &journal,
                                      const Fields &fields);
std::vector<std::string> ops_alerts(const Registry &registry);

std::vector<std::string> srch_filter(Registry &registry, const Fields &fields);
std::vector<std::string> srch_leaderboard(Registry &registry,
                                          const Fields &fields);

std::vector<std::string> met_report(const Registry &registry);
std::vector<std::string> met_inspect(const Filter &record);
i64 met_mean(const std::vector<i64> &values);
i64 met_median(std::vector<i64> values);
i64 met_percentile(std::vector<i64> values, i64 numerator, i64 denominator);

}  // namespace engine

#include "common.hpp"

using namespace std;
using namespace engine;

static string field_or(const Fields &fields, const string &key,
                       const string &fallback) {
  // Raw field lookup with a documented default.
  Fields::const_iterator found = fields.find(key);
  if (found == fields.end()) {
    return fallback;
  }
  return found->second;
}

static bool has_field(const Fields &fields, const string &key) {
  // Presence probe used by predicate collection.
  return fields.find(key) != fields.end();
}

struct Predicates {
  bool empty = false;
  bool has_category = false;
  bool has_style = false;
  bool has_tag = false;
  bool has_min = false;
  bool has_max = false;
  string category;
  string style;
  string tag;
  i64 min_rating = 0;
  i64 max_rating = 100;
};

static Predicates collect_predicates(const Fields &fields) {
  // Normalize FILTER predicates into one comparison bundle.
  Predicates preds;
  if (has_field(fields, "category")) {
    preds.has_category = true;
    string value = fields.at("category");
    preds.category = (value == "-") ? string() : value;
  }
  if (has_field(fields, "style")) {
    preds.has_style = true;
    preds.style = lex_style(fields.at("style"));
  }
  if (has_field(fields, "tag")) {
    preds.has_tag = true;
    string value = fields.at("tag");
    for (char &ch : value) {
      ch = static_cast<char>(tolower(ch));
    }
    preds.tag = value;
  }
  if (has_field(fields, "min_rating")) {
    preds.has_min = true;
    preds.min_rating = dom_rating(fields.at("min_rating"));
  }
  if (has_field(fields, "max_rating")) {
    preds.has_max = true;
    preds.max_rating = dom_rating(fields.at("max_rating"));
  }
  if (preds.has_min && preds.has_max && preds.min_rating > preds.max_rating) {
    preds.empty = true;
  }
  return preds;
}

static bool matches(const Filter &record, const Predicates &preds) {
  // Conjunctive predicate evaluation with short-circuit guards.
  if (preds.empty) {
    return false;
  }
  if (preds.has_category) {
    const string wanted = preds.category.empty() ? string("-") : preds.category;
    if (record.category_text() != wanted) {
      return false;
    }
  }
  if (preds.has_style && record.style != preds.style) {
    return false;
  }
  if (preds.has_tag) {
    bool found = false;
    for (const string &tag : record.tags) {
      if (tag == preds.tag) {
        found = true;
        break;
      }
    }
    if (!found) {
      return false;
    }
  }
  if (preds.has_min && record.rating < preds.min_rating) {
    return false;
  }
  if (preds.has_max && record.rating > preds.max_rating) {
    return false;
  }
  return true;
}

vector<string> engine::srch_filter(Registry &registry, const Fields &fields) {
  // Render matches ordered by rating desc, uses desc, identifier asc.
  Predicates preds = collect_predicates(fields);
  vector<Filter> rows;
  for (const Filter &record : registry.values()) {
    if (matches(record, preds)) {
      rows.push_back(record);
    }
  }
  sort(rows.begin(), rows.end(), [](const Filter &left, const Filter &right) {
    if (left.rating != right.rating) {
      return left.rating > right.rating;
    }
    if (left.uses != right.uses) {
      return left.uses > right.uses;
    }
    return left.id < right.id;
  });
  char buffer[64];
  snprintf(buffer, sizeof(buffer), "%lld", static_cast<i64>(rows.size()));
  vector<string> lines;
  lines.push_back("OK FILTER " + string(buffer));
  for (const Filter &record : rows) {
    lines.push_back(record.to_row());
  }
  return lines;
}

vector<string> engine::srch_leaderboard(Registry &registry,
                                        const Fields &fields) {
  // Rank records by uses desc, rating desc, identifier asc.
  const string raw = field_or(fields, "k", "");
  if (raw.empty()) {
    throw Error("BAD_K");
  }
  for (char ch : raw) {
    if (!isdigit(static_cast<unsigned char>(ch))) {
      throw Error("BAD_K");
    }
  }
  i64 k = 0;
  for (char ch : raw) {
    if (k < 100) {
      k = k * 10 + (ch - '0');
    }
  }
  if (k < 1) {
    throw Error("BAD_K");
  }
  if (k > 100) {
    k = 100;
  }
  const bool restrict = has_field(fields, "style");
  string style;
  if (restrict) {
    style = lex_style(fields.at("style"));
  }
  vector<Filter> pool;
  for (const Filter &record : registry.values()) {
    if (restrict && record.style != style) {
      continue;
    }
    pool.push_back(record);
  }
  sort(pool.begin(), pool.end(), [](const Filter &left, const Filter &right) {
    if (left.uses != right.uses) {
      return left.uses > right.uses;
    }
    if (left.rating != right.rating) {
      return left.rating > right.rating;
    }
    return left.id < right.id;
  });
  i64 limit = static_cast<i64>(pool.size()) < k ? static_cast<i64>(pool.size()) : k;
  char buffer[64];
  snprintf(buffer, sizeof(buffer), "%lld", limit);
  vector<string> lines;
  lines.push_back("OK LEADERBOARD " + string(buffer));
  for (i64 index = 0; index < limit; ++index) {
    const Filter &record = pool[static_cast<size_t>(index)];
    snprintf(buffer, sizeof(buffer), "%lld %s %lld %lld", index + 1,
             record.id.c_str(), record.uses, record.rating);
    lines.push_back(string(buffer));
  }
  return lines;
}

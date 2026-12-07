#include "common.hpp"

#include <iostream>

using namespace std;
using namespace engine;

namespace {

bool report_key(const string& key) {
  return key == "type" || key == "minlevel" || key == "sort" || key == "top";
}

void handle_report(Engine& engine, const ArgMap& pairs) {
  for (ArgMap::const_iterator it = pairs.begin(); it != pairs.end(); ++it) {
    if (!report_key(it->first)) {
      printf("ERR BAD_ARG\n");
      return;
    }
  }
  if (!engine.realm.initialized) {
    printf("ERR NO_KINGDOM\n");
    return;
  }
  int kind = -1;
  ArgMap::const_iterator type_it = pairs.find("type");
  if (type_it != pairs.end() && !type_index(type_it->second, kind)) {
    printf("ERR BAD_TYPE\n");
    return;
  }
  i64 minlevel = 1;
  string error;
  if (!opt_int_arg(pairs, "minlevel", minlevel, error) || minlevel < 1 ||
      minlevel > MAX_LEVEL) {
    printf("ERR BAD_VALUE\n");
    return;
  }
  string mode = pairs.count("sort") > 0 ? pairs.at("sort") : "score";
  if (!valid_sort(mode)) {
    printf("ERR BAD_ARG\n");
    return;
  }
  i64 limit = -1;
  if (!opt_int_arg(pairs, "top", limit, error) ||
      (pairs.count("top") > 0 && (limit < 1 || limit > MAX_STRUCTURES))) {
    printf("ERR BAD_VALUE\n");
    return;
  }
  vector<Structure> matched = filter_structures(engine.realm.structures, kind, minlevel);
  vector<Structure> ordered = top_k(sort_structures(matched, mode), limit);
  Summary summary = summarize(matched);
  cout << format_header(summary, ordered.size()) << "\n";
  for (size_t index = 0; index < ordered.size(); ++index) {
    cout << format_row(ordered[index]) << "\n";
  }
}

void dispatch(Engine& engine, const ParsedLine& parsed) {
  const string& verb = parsed.verb;
  if (verb == "INIT") {
    engine.init(parsed.pairs);
  } else if (verb == "BUILD") {
    engine.build(parsed.pairs);
  } else if (verb == "UPGRADE") {
    engine.upgrade(parsed.pairs);
  } else if (verb == "TICK") {
    engine.tick(parsed.pairs);
  } else if (verb == "DIPLOMACY") {
    engine.diplomacy(parsed.pairs);
  } else if (verb == "MARCH") {
    engine.march(parsed.pairs);
  } else if (verb == "REPORT") {
    handle_report(engine, parsed.pairs);
  } else if (verb == "ROLLBACK") {
    engine.rollback(parsed.pairs);
  } else {
    printf("ERR UNKNOWN_CMD\n");
  }
}

}  // namespace

int main() {
  Engine engine;
  string raw;
  while (getline(cin, raw)) {
    if (is_blank(raw)) {
      continue;
    }
    ParsedLine parsed = parse_line(raw);
    if (!parsed.error.empty()) {
      printf("ERR %s\n", parsed.error.c_str());
      continue;
    }
    if (parsed.verb == "EXIT" || parsed.verb == "QUIT") {
      if (!parsed.pairs.empty()) {
        printf("ERR BAD_ARG\n");
        continue;
      }
      return 0;
    }
    dispatch(engine, parsed);
  }
  return 0;
}

#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

// Session object binding the registry, journal and command table.
struct Engine {
  Registry registry;
  Journal journal;

  vector<string> inspect(const Fields &fields) {
    // Resolve an identifier and render its detail block.
    string ident;
    Fields::const_iterator found = fields.find("id");
    if (found != fields.end()) {
      ident = found->second;
    }
    const Filter *record = registry.get(ident);
    if (record == nullptr) {
      throw Error("NOT_FOUND");
    }
    return met_inspect(*record);
  }

  vector<string> dispatch(const string &verb, const Fields &fields) {
    // Table-and-branch router with explicit verb comparisons.
    if (verb == "REGISTER") {
      return ops_register(registry, journal, fields);
    }
    if (verb == "UPDATE") {
      return ops_update(registry, journal, fields);
    }
    if (verb == "REMOVE") {
      return ops_remove(registry, journal, fields);
    }
    if (verb == "ROLLBACK") {
      return ops_rollback(registry, journal, fields);
    }
    if (verb == "FILTER") {
      return srch_filter(registry, fields);
    }
    if (verb == "LEADERBOARD") {
      return srch_leaderboard(registry, fields);
    }
    if (verb == "REPORT") {
      return met_report(registry);
    }
    if (verb == "INSPECT") {
      return inspect(fields);
    }
    throw Error("BAD_COMMAND");
  }
};

bool is_exit(const string &verb) {
  // Exit aliases accepted at any point in the stream.
  return verb == "EXIT" || verb == "QUIT" || verb == "EOF";
}

bool is_blank(const string &line) {
  // A line counts as blank when it holds only ASCII whitespace.
  for (char ch : line) {
    if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
      return false;
    }
  }
  return true;
}

}  // namespace

int main(void) {
  // Read commands until EOF or an exit verb, flushing each block.
  Engine engine;
  string line;
  while (getline(cin, line)) {
    if (is_blank(line)) {
      continue;
    }
    Line parsed;
    try {
      parsed = lex_parse_line(line);
    } catch (const Error &err) {
      cout << "ERR " << err.code << "\n";
      continue;
    }
    if (is_exit(parsed.verb)) {
      break;
    }
    try {
      vector<string> lines = engine.dispatch(parsed.verb, parsed.fields);
      for (const string &text : lines) {
        cout << text << "\n";
      }
    } catch (const Error &err) {
      cout << "ERR " << err.code << "\n";
    }
  }
  return 0;
}

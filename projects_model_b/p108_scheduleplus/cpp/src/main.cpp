#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const set<string> ADD_KEYS = {"id", "title", "dur", "pri", "start", "tag"};
const set<string> UPDATE_KEYS = {"id", "dur", "pri", "start", "progress", "title", "tag"};
const set<string> ID_ONLY = {"id"};
const set<string> FILTER_KEYS = {"key", "op", "val"};
const set<string> ROLLBACK_KEYS = {"n"};

vector<string> dispatch(Operations &ops, const Frame &frame) {
  if (frame.command == "ADD") {
    return ops.add(lex_pairs(frame.tokens, ADD_KEYS));
  }
  if (frame.command == "UPDATE") {
    return ops.update(lex_pairs(frame.tokens, UPDATE_KEYS));
  }
  if (frame.command == "REMOVE") {
    return ops.remove(lex_pairs(frame.tokens, ID_ONLY));
  }
  if (frame.command == "INSPECT") {
    return ops.inspect(lex_pairs(frame.tokens, ID_ONLY));
  }
  if (frame.command == "ROLLBACK") {
    return ops.rollback(lex_pairs(frame.tokens, ROLLBACK_KEYS));
  }
  if (frame.command == "FILTER") {
    return srch_filter(ops.registry, lex_pairs(frame.tokens, FILTER_KEYS));
  }
  if (frame.command == "PLAN") {
    if (!frame.tokens.empty()) {
      throw Failure{Status::Syntax};
    }
    return srch_plan(ops.registry);
  }
  if (frame.command == "REPORT") {
    if (!frame.tokens.empty()) {
      throw Failure{Status::Syntax};
    }
    return met_report(ops.registry);
  }
  throw Failure{Status::Unknown};
}

}  // namespace

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  Registry registry;
  Journal journal;
  Operations ops(registry, journal);
  string line;
  while (getline(cin, line)) {
    const Frame frame = lex_decode(line);
    if (frame.blank) {
      continue;
    }
    if (frame.command == "EXIT" || frame.command == "QUIT") {
      return 0;
    }
    try {
      for (const string &text : dispatch(ops, frame)) {
        cout << text << "\n";
      }
    } catch (const Failure &failure) {
      cout << "ERR " << code_text(failure.code) << "\n";
    }
  }
  return 0;
}

#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

Outcome handle(OperationEngine &engine, const vector<string> &tokens) {
  const string head = tokens[0];
  check_arity(tokens);
  if (head == "EXIT" || head == "QUIT") {
    return {{"BYE"}, true};
  }
  if (head == "INIT") {
    return {engine.op_init(tokens), false};
  }
  if (head == "REGISTER") {
    return {engine.op_register(tokens), false};
  }
  if (head == "RUN") {
    return {engine.op_run(tokens), false};
  }
  if (head == "TUNE") {
    return {engine.op_tune(tokens), false};
  }
  if (head == "INSPECT") {
    return {engine.op_inspect(tokens), false};
  }
  if (head == "FILTER") {
    const i64 floor = parse_unsigned(tokens[1], 0, 2000000000);
    if (!is_filter_class(tokens[2])) {
      throw LexError(Status::BadArg);
    }
    return {filter_drivers(engine.registry().all_drivers(), floor, tokens[2]), false};
  }
  if (head == "LEADERBOARD") {
    const i64 top_k = parse_unsigned(tokens[1], 1, 64);
    return {leaderboard(engine.registry().all_drivers(), top_k), false};
  }
  if (head == "STATS") {
    return {{render_stats(engine.registry().all_drivers())}, false};
  }
  if (head == "ROLLBACK") {
    return {engine.op_rollback(tokens), false};
  }
  return {{"ERR SYNTAX"}, false};
}

}  // namespace

int main() {
  Registry registry;
  JournalLog journal;
  OperationEngine engine(registry, journal);
  string line;
  while (getline(cin, line)) {
    size_t start = 0;
    while (start < line.size() && isspace(static_cast<unsigned char>(line[start])) != 0) {
      start += 1;
    }
    size_t end = line.size();
    while (end > start && isspace(static_cast<unsigned char>(line[end - 1])) != 0) {
      end -= 1;
    }
    if (start == end) {
      continue;
    }
    const string trimmed = line.substr(start, end - start);
    Outcome outcome;
    try {
      outcome = handle(engine, tokenize(trimmed));
    } catch (const LexError &err) {
      outcome.lines = {string("ERR ") + status_code(err.code)};
      outcome.stop = false;
    }
    for (const string &text : outcome.lines) {
      cout << text << "\n";
    }
    if (outcome.stop) {
      return 0;
    }
  }
  return 0;
}

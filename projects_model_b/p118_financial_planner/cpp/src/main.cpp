#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
vector<string> dispatch(OperationEngine &engine, const string &command,
                        const vector<string> &tokens) {
  if (command == "REPORT") {
    auto pairs = parse_pairs(tokens, {"period"});
    require_keys(pairs, {"period"});
    Period spec = parse_period(pairs.at("period"));
    vector<Entry> selected = select_entries(engine.registry().entries, spec);
    Summary summary = summarize(selected, pairs.at("period"));
    return {format_report(summary)};
  }
  if (command == "LEADERBOARD") {
    auto pairs = parse_pairs(tokens, {"metric", "k"});
    require_keys(pairs, {"metric"});
    string metric = decode_choice(pairs.at("metric"), {"spend", "util", "funded"});
    i64 wanted = 3;
    auto optional = pairs.find("k");
    if (optional != pairs.end()) {
      wanted = decode_int(optional->second, 1, 100);
    }
    vector<Row> rows;
    string unit;
    if (metric == "spend") {
      rows = spend_rows(engine.registry().entries);
      unit = "cents";
    } else if (metric == "util") {
      rows = util_rows(engine.registry());
      unit = "bp";
    } else {
      rows = funded_rows(engine.registry());
      unit = "cents";
    }
    return format_leaderboard(metric, top_k(rows, wanted), unit);
  }
  return engine.apply(command, tokens);
}
}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  Registry registry;
  Journal journal;
  OperationEngine engine(registry, journal);
  string line;
  while (std::getline(std::cin, line)) {
    vector<string> tokens;
    bool present = false;
    try {
      present = tokenize(line, tokens);
    } catch (const Failure &failure) {
      std::cout << "ERR " << failure.code << "\n";
      continue;
    }
    if (!present) {
      continue;
    }
    string command = command_of(tokens);
    if (command == "EXIT" || command == "QUIT") {
      break;
    }
    try {
      vector<string> lines = dispatch(engine, command, tokens);
      for (const string &item : lines) {
        std::cout << item << "\n";
      }
    } catch (const Failure &failure) {
      std::cout << "ERR " << failure.code << "\n";
    }
  }
  return 0;
}

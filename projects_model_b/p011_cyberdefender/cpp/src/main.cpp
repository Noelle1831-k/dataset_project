#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

namespace {

string upperCopy(const string& text) {
  string result = text;
  for (char& ch : result) {
    ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  }
  return result;
}

string decodeFilterStatus(const string& token) {
  if (upperCopy(token) == "ANY") {
    return "ANY";
  }
  return parseStatus(token);
}

vector<string> handleFilter(OperationEngine& engine, const vector<string>& args) {
  map<string, string> pairs = parsePairs(
      args, {"status", "min_severity", "min_confidence", "source", "limit"});
  string status = "ANY";
  if (pairs.find("status") != pairs.end()) {
    status = decodeFilterStatus(pairs.at("status"));
  }
  int min_severity = 1;
  if (pairs.find("min_severity") != pairs.end()) {
    min_severity = static_cast<int>(parseUint(pairs.at("min_severity"), 1, 5));
  }
  int min_confidence = 0;
  if (pairs.find("min_confidence") != pairs.end()) {
    min_confidence = static_cast<int>(parseUint(pairs.at("min_confidence"), 0, 10000));
  }
  string source;
  bool has_source = pairs.find("source") != pairs.end();
  if (has_source) {
    source = parseSource(pairs.at("source"));
  }
  int limit = 200;
  if (pairs.find("limit") != pairs.end()) {
    limit = static_cast<int>(parseUint(pairs.at("limit"), 1, 200));
  }
  vector<Threat> hits = filterRecords(engine.registry.snapshot(), status, min_severity,
                                      min_confidence, source, has_source, limit);
  vector<string> lines;
  lines.push_back("OK FILTER count=" + to_string(hits.size()));
  for (const Threat& item : hits) {
    lines.push_back("THREAT " + formatRecord(item));
  }
  return lines;
}

vector<string> handleLeaderboard(OperationEngine& engine, const vector<string>& args) {
  if (args.size() > 1) {
    throw ProtocolError("SYNTAX");
  }
  int count = 3;
  if (!args.empty()) {
    count = static_cast<int>(parseUint(args[0], 1, 50));
  }
  vector<Threat> ranked = topOpen(engine.registry.snapshot(), count);
  vector<string> lines;
  lines.push_back("OK LEADERBOARD count=" + to_string(ranked.size()));
  int rank = 0;
  for (const Threat& item : ranked) {
    rank += 1;
    lines.push_back(formatRank(rank, item));
  }
  return lines;
}

vector<string> handleReport(OperationEngine& engine, const vector<string>& args) {
  if (!args.empty()) {
    throw ProtocolError("SYNTAX");
  }
  ReportStats stats = computeReport(engine.registry.snapshot());
  return {formatReport(stats)};
}

}  // namespace

vector<string> engine::dispatch(OperationEngine& engine,
                                const vector<string>& tokens) {
  string command = upperCopy(tokens[0]);
  vector<string> args(tokens.begin() + 1, tokens.end());
  if (command == "REGISTER") {
    return engine.handleRegister(args);
  }
  if (command == "UPDATE") {
    return engine.handleUpdate(args);
  }
  if (command == "REMOVE") {
    return engine.handleRemove(args);
  }
  if (command == "ROLLBACK") {
    return engine.handleRollback(args);
  }
  if (command == "FILTER") {
    return handleFilter(engine, args);
  }
  if (command == "LEADERBOARD") {
    return handleLeaderboard(engine, args);
  }
  if (command == "REPORT") {
    return handleReport(engine, args);
  }
  throw ProtocolError("SYNTAX");
}

vector<string> engine::run(const vector<string>& lines) {
  OperationEngine engine;
  vector<string> output;
  for (const string& raw : lines) {
    vector<string> tokens;
    try {
      tokens = tokenize(raw);
    } catch (const ProtocolError& error) {
      output.push_back("ERR " + error.code());
      continue;
    }
    if (tokens.empty()) {
      continue;
    }
    string command = upperCopy(tokens[0]);
    if (command == "EXIT" || command == "QUIT") {
      if (tokens.size() > 1) {
        output.push_back("ERR SYNTAX");
        continue;
      }
      break;
    }
    try {
      vector<string> produced = dispatch(engine, tokens);
      output.insert(output.end(), produced.begin(), produced.end());
    } catch (const ProtocolError& error) {
      output.push_back("ERR " + error.code());
    } catch (...) {
      output.push_back("ERR ARG");
    }
  }
  return output;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  vector<string> lines;
  string line;
  while (getline(cin, line)) {
    lines.push_back(line);
  }
  vector<string> output = engine::run(lines);
  for (const string& item : output) {
    cout << item << '\n';
  }
  return 0;
}

#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string trimLine(const string &raw) {
  size_t begin = 0;
  size_t end = raw.size();
  while (begin < end && isspace(static_cast<unsigned char>(raw[begin]))) begin += 1;
  while (end > begin && isspace(static_cast<unsigned char>(raw[end - 1]))) end -= 1;
  return raw.substr(begin, end - begin);
}

}  // namespace

int main(void) {
  ios::sync_with_stdio(false);
  Registry registry;
  Journal journal;
  OperationEngine engine(registry, journal);
  SearchEngine searcher(registry);
  MetricsCalculator metrics(registry);
  string raw;
  string verb;
  RawList rawFields;
  while (getline(cin, raw)) {
    string line = trimLine(raw);
    if (line.empty()) continue;
    lexTokenize(line, verb, rawFields);
    if (verb.empty()) continue;
    FieldMap fields;
    if (lexCollect(rawFields, fields) != Status::Ok) {
      cout << "ERR " << statusCode(Status::Syntax) << "\n";
      continue;
    }
    vector<string> lines;
    bool stop = false;
    if (verb == "EXIT" || verb == "QUIT") {
      stop = true;
    } else if (verb == "REGISTER") {
      lines = engine.registerCmd(fields);
    } else if (verb == "UPDATE") {
      lines = engine.updateCmd(fields);
    } else if (verb == "REMOVE") {
      lines = engine.removeCmd(fields);
    } else if (verb == "ROLLBACK") {
      lines = engine.rollbackCmd(fields);
    } else if (verb == "FILTER") {
      lines = searcher.filterCmd(fields);
    } else if (verb == "LEADERBOARD") {
      lines = searcher.leaderboardCmd(fields);
    } else if (verb == "REPORT") {
      lines = metrics.reportCmd(fields);
    } else if (verb == "INSPECT") {
      lines = metrics.inspectCmd(fields);
    } else {
      lines = vector<string>{"ERR " + string(statusCode(Status::UnknownCmd))};
    }
    for (const string &out : lines) cout << out << "\n";
    if (stop) break;
  }
  return 0;
}

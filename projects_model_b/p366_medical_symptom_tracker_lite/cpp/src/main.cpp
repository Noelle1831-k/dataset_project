#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string trimLine(const string& text) {
  size_t begin = 0;
  size_t end = text.size();
  while (begin < end && isspace(static_cast<unsigned char>(text[begin]))) {
    begin += 1;
  }
  while (end > begin && isspace(static_cast<unsigned char>(text[end - 1]))) {
    end -= 1;
  }
  return text.substr(begin, end - begin);
}

vector<string> handleReport(const Registry& registry, const Fields& fields) {
  ReportScope scope = parseReport(fields);
  vector<Entry> entries;
  for (const Entry& entry : registry.allEntries()) {
    bool hit = scope.key == "patient" ? entry.patient == scope.value
                                      : entry.symptom == scope.value;
    if (hit) {
      entries.push_back(entry);
    }
  }
  Rollup stats = computeRollup(entries);
  if (!stats.valid) {
    return {"ERR EMPTY"};
  }
  return {renderReport(scope, stats)};
}

}  // namespace

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  Registry registry;
  Journal journal;
  vector<string> out;

  map<string, function<vector<string>(const Fields&)>> handlers;
  handlers["LOG"] = [&registry, &journal](const Fields& fields) {
    return handleLog(registry, journal, fields);
  };
  handlers["UPDATE"] = [&registry, &journal](const Fields& fields) {
    return handleUpdate(registry, journal, fields);
  };
  handlers["REMOVE"] = [&registry, &journal](const Fields& fields) {
    return handleRemove(registry, journal, fields);
  };
  handlers["ROLLBACK"] = [&registry, &journal](const Fields& fields) {
    return handleRollback(registry, journal, fields);
  };
  handlers["FILTER"] = [&registry](const Fields& fields) {
    return renderFilter(filterEntries(registry, parseFilter(fields)));
  };
  handlers["REPORT"] = [&registry](const Fields& fields) {
    return handleReport(registry, fields);
  };
  handlers["LEADERBOARD"] = [&registry](const Fields& fields) {
    return renderLeaderboard(leaderboard(registry, parseLeaderboard(fields)));
  };

  string raw;
  while (getline(cin, raw)) {
    string line = trimLine(raw);
    if (line.empty()) {
      continue;
    }
    Parsed parsed;
    try {
      parsed = parseLine(line);
    } catch (const ProtocolError& error) {
      out.push_back("ERR " + error.code);
      continue;
    }
    if (parsed.command == "EXIT" || parsed.command == "QUIT") {
      if (!parsed.fields.empty()) {
        out.push_back("ERR SYNTAX");
        continue;
      }
      out.push_back("BYE");
      break;
    }
    auto handler = handlers.find(parsed.command);
    if (handler == handlers.end()) {
      out.push_back("ERR SYNTAX");
      continue;
    }
    try {
      vector<string> produced = handler->second(parsed.fields);
      out.insert(out.end(), produced.begin(), produced.end());
    } catch (const ProtocolError& error) {
      out.push_back("ERR " + error.code);
    }
  }

  for (const string& row : out) {
    cout << row << "\n";
  }
  return 0;
}

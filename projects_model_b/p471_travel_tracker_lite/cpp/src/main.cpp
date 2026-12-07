#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
Registry registry;
Journal journal;
OperationEngine engineRef(registry, journal);

const map<string, vector<string>> &allowedKeys() {
  static const map<string, vector<string>> allowed = {
      {"REGISTER", {"id", "dest", "days", "budget", "mode"}},
      {"UPDATE", {"id", "days", "budget"}},
      {"REMOVE", {"id"}},
      {"ROLLBACK", {"n"}},
      {"FILTER", FILTER_KEYS},
      {"LEADERBOARD", {"top"}},
      {"REPORT", {}},
  };
  return allowed;
}

Result handleRegister(const map<string, string> &pairs) {
  string id = decodeWord(requireKey(pairs, "id"), ID_MIN, ID_MAX);
  string dest = decodeWord(requireKey(pairs, "dest"), DEST_MIN, DEST_MAX);
  i64 days = decodeInt(requireKey(pairs, "days"), DAYS_MIN, DAYS_MAX);
  i64 budget = decodeInt(requireKey(pairs, "budget"), BUDGET_MIN, BUDGET_MAX);
  string mode = parseMode(requireKey(pairs, "mode"));
  Trip trip = engineRef.registerTrip(id, dest, days, budget, mode);
  Result result;
  result.lines.push_back("OK REGISTER id=" + trip.tripId + " mode=" + trip.mode +
                         " score=" + to_string(trip.score));
  return result;
}

Result handleUpdate(const map<string, string> &pairs) {
  Trip trip = engineRef.updateTrip(requireKey(pairs, "id"),
                                   decodeInt(requireKey(pairs, "days"), DAYS_MIN, DAYS_MAX),
                                   decodeInt(requireKey(pairs, "budget"), BUDGET_MIN, BUDGET_MAX));
  Result result;
  result.lines.push_back("OK UPDATE id=" + trip.tripId + " days=" + to_string(trip.days) +
                         " budget=" + to_string(trip.budget) +
                         " score=" + to_string(trip.score));
  return result;
}

Result handleFilter(const map<string, string> &pairs) {
  FilterSpec spec;
  if (pairs.count("mode") != 0) {
    spec.hasMode = true;
    spec.mode = parseMode(pairs.at("mode"));
  }
  if (pairs.count("min_days") != 0) {
    spec.hasMinDays = true;
    spec.minDays = decodeInt(pairs.at("min_days"), 0, DAYS_MAX);
  }
  if (pairs.count("max_days") != 0) {
    spec.hasMaxDays = true;
    spec.maxDays = decodeInt(pairs.at("max_days"), 0, DAYS_MAX);
  }
  if (pairs.count("min_score") != 0) {
    spec.hasMinScore = true;
    spec.minScore = decodeInt(pairs.at("min_score"), 0, SCORE_CAP);
  }
  i64 limit = -1;
  if (pairs.count("limit") != 0) {
    limit = decodeInt(pairs.at("limit"), 1, 100);
  }
  string sortKey = pairs.count("sort") != 0 ? pairs.at("sort") : "id";
  decodeChoice(sortKey, SORT_KEYS);
  string order = pairs.count("order") != 0 ? pairs.at("order") : "asc";
  decodeChoice(order, ORDERS);
  vector<Trip> rows = select(registry, spec, sortKey, order == "desc", limit);
  Result result;
  result.lines.push_back("RESULT count=" + to_string(rows.size()));
  for (const Trip &trip : rows) {
    result.lines.push_back(renderRow(trip));
  }
  return result;
}

Result handleBoard(const map<string, string> &pairs) {
  i64 top = decodeInt(pairs.count("top") != 0 ? pairs.at("top") : "5", 1, 100);
  vector<Trip> rows = leaderboard(registry, top);
  Result result;
  result.lines.push_back("BOARD count=" + to_string(rows.size()));
  for (size_t index = 0; index < rows.size(); ++index) {
    result.lines.push_back("RANK pos=" + to_string(index + 1) + " id=" + rows[index].tripId +
                           " score=" + to_string(rows[index].score));
  }
  return result;
}

Result dispatch(const vector<string> &tokens) {
  string name = commandOf(tokens);
  if (name == "EXIT" || name == "QUIT") {
    if (tokens.size() > 1) {
      throw Problem("SYNTAX");
    }
    Result result;
    result.stop = true;
    return result;
  }
  map<string, string> pairs = parsePairs(tokens, allowedKeys().at(name));
  if (name == "REGISTER") {
    return handleRegister(pairs);
  }
  if (name == "UPDATE") {
    return handleUpdate(pairs);
  }
  if (name == "REMOVE") {
    Trip trip = engineRef.removeTrip(requireKey(pairs, "id"));
    Result result;
    result.lines.push_back("OK REMOVE id=" + trip.tripId + " removed=1");
    return result;
  }
  if (name == "ROLLBACK") {
    i64 count = engineRef.rollback(decodeInt(requireKey(pairs, "n"), 1, 64));
    Result result;
    result.lines.push_back("OK ROLLBACK n=" + to_string(count) +
                           " left=" + to_string(journal.size()));
    return result;
  }
  if (name == "FILTER") {
    return handleFilter(pairs);
  }
  if (name == "LEADERBOARD") {
    return handleBoard(pairs);
  }
  Result result;
  result.lines.push_back(renderReport(summarize(registry)));
  return result;
}
}  // namespace

int engine::runStream() {
  string line;
  while (getline(cin, line)) {
    vector<string> tokens = splitLine(line);
    if (tokens.empty()) {
      continue;
    }
    Result result;
    try {
      result = dispatch(tokens);
    } catch (const Problem &issue) {
      result.lines.push_back("ERR " + issue.code);
    }
    for (const string &out : result.lines) {
      cout << out << "\n";
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}

int main() { return engine::runStream(); }

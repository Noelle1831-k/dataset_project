#include "common.hpp"

namespace engine {
using namespace std;

namespace {

const map<string, vector<string>> kAllowed = {
    {"INIT", {"era", "food", "wood", "stone", "gold"}},
    {"BUILD", {"id", "type"}},
    {"UPGRADE", {"id"}},
    {"DEMOLISH", {"id"}},
    {"TICK", {"n"}},
    {"ROLLBACK", {"n"}},
    {"QUERY", {"type", "min_level", "sort", "order", "k", "mode"}},
};

const map<string, vector<string>> kRequired = {
    {"INIT", {}},
    {"BUILD", {"id", "type"}},
    {"UPGRADE", {"id"}},
    {"DEMOLISH", {"id"}},
    {"TICK", {}},
    {"ROLLBACK", {}},
    {"QUERY", {}},
};

string upperVerb(const string &raw) {
  string verb = raw;
  for (char &ch : verb) {
    if (ch >= 'a' && ch <= 'z') {
      ch = static_cast<char>(ch - 32);
    }
  }
  return verb;
}

}  // namespace

class Cli {
 public:
  using Handler = vector<string> (Cli::*)(const map<string, string> &);
  struct Result {
    vector<string> lines;
    bool stop = false;
  };

  Cli() {
    routes_["INIT"] = &Cli::cmdInit;
    routes_["BUILD"] = &Cli::cmdBuild;
    routes_["UPGRADE"] = &Cli::cmdUpgrade;
    routes_["DEMOLISH"] = &Cli::cmdDemolish;
    routes_["TICK"] = &Cli::cmdTick;
    routes_["ROLLBACK"] = &Cli::cmdRollback;
    routes_["QUERY"] = &Cli::cmdQuery;
  }

  Result handleLine(const string &raw) {
    vector<string> tokens = lexTokenize(raw);
    if (tokens.empty()) {
      return Result{};
    }
    string verb = upperVerb(tokens[0]);
    if (verb == "EXIT" || verb == "QUIT") {
      Result result;
      result.stop = true;
      return result;
    }
    if (kAllowed.count(verb) == 0) {
      return Result{{"ERR SYNTAX"}, false};
    }
    try {
      ParsedLine parsed = lexParseLine(raw, kAllowed.at(verb), kRequired.at(verb));
      Handler handler = routes_[verb];
      return Result{(this->*handler)(parsed.fields), false};
    } catch (const CommandError &error) {
      return Result{{"ERR " + error.code}, false};
    } catch (...) {
      return Result{{"ERR INTERNAL"}, false};
    }
  }

 private:
  void requireState() const {
    if (!initialized_) {
      throw CommandError("NOT_INIT");
    }
  }

  vector<string> mutate(const string &label, const function<vector<string>()> &action) {
    requireState();
    journal_.record(label, state_, registry_.all());
    try {
      return action();
    } catch (...) {
      journal_.dropLast();
      throw;
    }
  }

  vector<string> cmdInit(const map<string, string> &fields) {
    string eraText = fields.count("era") > 0 ? fields.at("era") : "1";
    int era = static_cast<int>(lexParseInt(eraText, 1, 3));
    Resources res;
    res.food = lexParseInt(fields.count("food") > 0 ? fields.at("food") : "120", 0, kResCap);
    res.wood = lexParseInt(fields.count("wood") > 0 ? fields.at("wood") : "80", 0, kResCap);
    res.stone = lexParseInt(fields.count("stone") > 0 ? fields.at("stone") : "60", 0, kResCap);
    res.gold = lexParseInt(fields.count("gold") > 0 ? fields.at("gold") : "40", 0, kResCap);
    state_ = domNewState(era, res);
    registry_ = Registry();
    journal_.clear();
    initialized_ = true;
    return {"INIT turn=0 era=" + eraName(era) + " " + opsResourceTail(state_)};
  }

  vector<string> cmdBuild(const map<string, string> &fields) {
    string id = lexParseIdent(fields.at("id"));
    string type = fields.at("type");
    lexRequireChoice(type, structTypes());
    return mutate("build:" + id, [&]() {
      return vector<string>{engine_.build(id, type)};
    });
  }

  vector<string> cmdUpgrade(const map<string, string> &fields) {
    string id = lexParseIdent(fields.at("id"));
    return mutate("upgrade:" + id, [&]() {
      return vector<string>{engine_.upgrade(id)};
    });
  }

  vector<string> cmdDemolish(const map<string, string> &fields) {
    string id = lexParseIdent(fields.at("id"));
    return mutate("demolish:" + id, [&]() {
      return vector<string>{engine_.demolish(id)};
    });
  }

  vector<string> cmdTick(const map<string, string> &fields) {
    int turns = static_cast<int>(
        lexParseInt(fields.count("n") > 0 ? fields.at("n") : "1", 1, 200));
    return mutate("tick:" + to_string(turns), [&]() {
      return engine_.tick(turns);
    });
  }

  vector<string> cmdRollback(const map<string, string> &fields) {
    int count = static_cast<int>(
        lexParseInt(fields.count("n") > 0 ? fields.at("n") : "1", 1, 64));
    requireState();
    Journal::Snapshot snapshot = journal_.rollback(count);
    state_ = snapshot.state;
    registry_.replace(snapshot.items);
    return {"ROLLBACK restored=" + to_string(count) + " label=" + snapshot.label +
            " turn=" + to_string(state_.turn) +
            " structures=" + to_string(snapshot.items.size())};
  }

  vector<string> cmdQuery(const map<string, string> &fields) {
    requireState();
    string mode = fields.count("mode") > 0 ? fields.at("mode") : "list";
    if (mode == "report") {
      return metricsReport(state_, registry_.all());
    }
    if (mode != "list") {
      throw CommandError("ARG");
    }
    string typeValue;
    const string *typePtr = nullptr;
    if (fields.count("type") > 0) {
      typeValue = fields.at("type");
      lexRequireChoice(typeValue, structTypes());
      typePtr = &typeValue;
    }
    int minValue = 0;
    const int *minPtr = nullptr;
    if (fields.count("min_level") > 0) {
      minValue = static_cast<int>(lexParseInt(fields.at("min_level"), 1, kMaxLevel));
      minPtr = &minValue;
    }
    string sortKey = fields.count("sort") > 0 ? fields.at("sort") : "id";
    lexRequireChoice(sortKey, searchKeys());
    string order = fields.count("order") > 0 ? fields.at("order") : "asc";
    lexRequireChoice(order, searchOrders());
    int k = fields.count("k") > 0 ? static_cast<int>(lexParseInt(fields.at("k"), 1, 64)) : 0;
    vector<Structure> items = searchFilter(registry_.all(), typePtr, minPtr);
    items = searchSort(items, sortKey, order, state_.era);
    items = searchTop(items, k);
    vector<string> lines;
    lines.push_back("QUERY count=" + to_string(items.size()) + " total=" +
                    to_string(registry_.count()));
    for (const Structure &st : items) {
      lines.push_back(searchRow(st, state_.era));
    }
    return lines;
  }

  State state_;
  Registry registry_;
  Journal journal_;
  OperationEngine engine_{state_, registry_};
  map<string, Handler> routes_;
  bool initialized_ = false;
};

}  // namespace engine

int main() {
  using namespace engine;
  using namespace std;
  Cli cli;
  string raw;
  vector<string> output;
  while (getline(cin, raw)) {
    Cli::Result result = cli.handleLine(raw);
    for (const string &line : result.lines) {
      output.push_back(line);
    }
    if (result.stop) {
      break;
    }
  }
  for (const string &line : output) {
    cout << line << "\n";
  }
  return 0;
}

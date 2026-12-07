#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

OpResult makeError(const string &text) {
  OpResult out;
  out.lines.push_back(text);
  return out;
}

OpResult handleFilter(OperationEngine &engine, const vector<string> &args) {
  if (!isMode(args[0])) {
    return makeError(errBadArg("mode"));
  }
  i64 low = 0;
  i64 high = MAX_BPS;
  if (args.size() >= 2) {
    LexResult decoded = decodeInt(args[1], 0, MAX_BPS);
    if (decoded.code != Status::Ok) {
      return makeError(errBadArg("min_bps"));
    }
    low = decoded.value;
  }
  if (args.size() == 3) {
    LexResult decoded = decodeInt(args[2], 0, MAX_BPS);
    if (decoded.code != Status::Ok) {
      return makeError(errBadArg("max_bps"));
    }
    high = decoded.value;
  }
  if (low > high) {
    return makeError(errBadArg("range"));
  }
  vector<Envelope> rows = filterEnvelopes(engine.registry().items(), args[0], low, high);
  OpResult out;
  out.lines.push_back("OK FILTER mode=" + args[0] + " min=" + to_string(low) +
                      " max=" + to_string(high) + " count=" + to_string(rows.size()));
  for (const Envelope &env : rows) {
    out.lines.push_back("ROW id=" + env.ident + " limit=" + to_string(env.limit) +
                        " spent=" + to_string(env.spent) + " util=" + to_string(utilBps(env)) +
                        " status=" + statusOf(env));
  }
  return out;
}

OpResult handleRollback(OperationEngine &engine, const vector<string> &args) {
  LexResult decoded = decodeInt(args[0], 1, 1000);
  if (decoded.code != Status::Ok) {
    return makeError(errBadArg("steps"));
  }
  vector<Envelope> envelopes;
  i64 alertsOut = 0;
  bool ok = engine.journal().rollback(decoded.value, envelopes, alertsOut);
  if (!ok) {
    return makeError("ERR ROLLBACK_RANGE " + to_string(decoded.value));
  }
  engine.registry().load(envelopes);
  engine.setAlerts(alertsOut);
  OpResult out;
  out.lines.push_back("OK ROLLBACK steps=" + to_string(decoded.value) +
                      " envelopes=" + to_string(envelopes.size()) +
                      " depth=" + to_string(engine.journal().depth()));
  return out;
}

OpResult dispatch(OperationEngine &engine, const vector<string> &tokens) {
  const string &head = tokens[0];
  if (!isKnown(head)) {
    return makeError(errUnknown(head));
  }
  if (!arityOk(head, tokens.size() - 1)) {
    return makeError(errSyntax(usageOf(head)));
  }
  vector<string> args(tokens.begin() + 1, tokens.end());
  if (head == "REGISTER") {
    OpResult out;
    out.lines = engine.registerEnvelope(args[0], args[1]);
    return out;
  }
  if (head == "SPEND") {
    OpResult out;
    out.lines = engine.spend(args[0], args[1]);
    return out;
  }
  if (head == "ADJUST") {
    OpResult out;
    out.lines = engine.adjust(args[0], args[1]);
    return out;
  }
  if (head == "REMOVE") {
    OpResult out;
    out.lines = engine.removeEnvelope(args[0]);
    return out;
  }
  if (head == "ROLLBACK") {
    return handleRollback(engine, args);
  }
  if (head == "FILTER") {
    return handleFilter(engine, args);
  }
  if (head == "REPORT") {
    OpResult out;
    out.lines = buildReport(engine.registry(), engine.alerts());
    return out;
  }
  OpResult out;
  out.stop = true;
  return out;
}

}  // namespace

int main() {
  ios::sync_with_stdio(false);
  Registry registry;
  JournalLog journal;
  OperationEngine engine(registry, journal);
  string line;
  while (getline(cin, line)) {
    vector<string> tokens = splitTokens(line);
    if (tokens.empty()) {
      continue;
    }
    OpResult result = dispatch(engine, tokens);
    for (const string &text : result.lines) {
      cout << text << '\n';
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}

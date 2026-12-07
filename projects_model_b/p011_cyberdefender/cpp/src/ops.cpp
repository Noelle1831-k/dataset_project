#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> kUpdateKeys = {"status", "severity", "confidence", "source"};

}  // namespace

string OperationEngine::decodeStatus(const string& token) const {
  return parseStatus(token);
}

vector<string> OperationEngine::handleRegister(const vector<string>& args) {
  map<string, string> pairs = parsePairs(
      args, {"id", "severity", "confidence", "source"});
  requireFields(pairs, {"id", "severity", "confidence", "source"});
  string tid = parseId(pairs.at("id"));
  if (registry.has(tid)) {
    throw ProtocolError("EXISTS");
  }
  int severity = static_cast<int>(parseUint(pairs.at("severity"), 1, 5));
  int confidence = static_cast<int>(parseUint(pairs.at("confidence"), 0, 10000));
  string source = parseSource(pairs.at("source"));
  Threat threat = makeThreat(tid, severity, confidence, source);
  registry.add(threat);
  vector<string> lines;
  lines.push_back("OK REGISTERED id=" + tid +
                  " risk=" + to_string(riskOf(threat)) +
                  " status=" + threat.status);
  if (shouldAlert(threat)) {
    lines.push_back(alertLine(threat));
  }
  return lines;
}

vector<string> OperationEngine::handleUpdate(const vector<string>& args) {
  if (args.empty()) {
    throw ProtocolError("ARG");
  }
  string tid = parseId(args[0]);
  vector<string> rest(args.begin() + 1, args.end());
  map<string, string> pairs = parsePairs(rest, kUpdateKeys);
  if (pairs.empty()) {
    throw ProtocolError("ARG");
  }
  const Threat* found = registry.get(tid);
  if (found == nullptr) {
    throw ProtocolError("NOTFOUND");
  }
  Threat old = cloneThreat(*found);
  Threat fresh = old;
  if (pairs.find("status") != pairs.end()) {
    string wanted = decodeStatus(pairs.at("status"));
    if (!transitionAllowed(old.status, wanted)) {
      throw ProtocolError("TRANSITION");
    }
    fresh.status = wanted;
  }
  if (pairs.find("severity") != pairs.end()) {
    fresh.severity = static_cast<int>(parseUint(pairs.at("severity"), 1, 5));
  }
  if (pairs.find("confidence") != pairs.end()) {
    fresh.confidence = static_cast<int>(parseUint(pairs.at("confidence"), 0, 10000));
  }
  if (pairs.find("source") != pairs.end()) {
    fresh.source = parseSource(pairs.at("source"));
  }
  bool unchanged = fresh.status == old.status && fresh.severity == old.severity &&
                   fresh.confidence == old.confidence && fresh.source == old.source;
  if (unchanged) {
    vector<string> lines;
    lines.push_back("OK UNCHANGED id=" + tid +
                    " risk=" + to_string(riskOf(fresh)) +
                    " status=" + fresh.status +
                    " revision=" + to_string(old.revision));
    return lines;
  }
  journal.recordRestore(old);
  fresh.revision = old.revision + 1;
  registry.put(fresh);
  vector<string> lines;
  lines.push_back("OK UPDATED id=" + tid +
                  " risk=" + to_string(riskOf(fresh)) +
                  " status=" + fresh.status +
                  " revision=" + to_string(fresh.revision));
  if (shouldAlert(fresh)) {
    lines.push_back(alertLine(fresh));
  }
  return lines;
}

vector<string> OperationEngine::handleRemove(const vector<string>& args) {
  if (args.empty()) {
    throw ProtocolError("ARG");
  }
  if (args.size() > 1) {
    throw ProtocolError("SYNTAX");
  }
  string tid = parseId(args[0]);
  const Threat* found = registry.get(tid);
  if (found == nullptr) {
    throw ProtocolError("NOTFOUND");
  }
  journal.recordDelete(cloneThreat(*found));
  registry.remove(tid);
  return {"OK REMOVED id=" + tid};
}

vector<string> OperationEngine::handleRollback(const vector<string>& args) {
  if (args.size() > 1) {
    throw ProtocolError("SYNTAX");
  }
  int steps = 1;
  if (!args.empty()) {
    steps = static_cast<int>(parseUint(args[0], 1, 50));
  }
  if (journal.depth() == 0) {
    throw ProtocolError("EMPTY");
  }
  pair<int, int> result = journal.rollback(registry, steps);
  return {"OK ROLLBACK applied=" + to_string(result.first) +
          " remaining=" + to_string(result.second)};
}

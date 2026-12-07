#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool isBlank(const string &line) {
  for (char ch : line) {
    if (!isspace(static_cast<unsigned char>(ch))) {
      return false;
    }
  }
  return true;
}

vector<string> handleRank(const PairMap &pairs, const Registry &registry) {
  vector<string> values;
  requireKeys(pairs, {"track", "k"}, values);
  const string trackId = parseIdentifier(values[0]);
  if (!registry.hasTrack(trackId)) {
    throw ProtocolError{"NOT_FOUND"};
  }
  const i64 limit = bounded(parseNonNeg(values[1]), kKLow, kKHigh);
  const vector<Entry> entries = rankEntries(registry, trackId, limit);
  if (entries.empty()) {
    throw ProtocolError{"EMPTY"};
  }
  return formatRank(registry, trackId, entries);
}

vector<string> handleReport(const PairMap &pairs, const Registry &registry) {
  vector<string> values;
  requireKeys(pairs, {}, values);
  if (registry.counts().laps == 0) {
    throw ProtocolError{"EMPTY"};
  }
  return formatReport(registry);
}

vector<string> handleRollback(const PairMap &pairs, OperationEngine &ops) {
  vector<string> values;
  requireKeys(pairs, {"steps"}, values);
  const i64 steps = bounded(parseNonNeg(values[0]), kStepsLow, kStepsHigh);
  if (static_cast<size_t>(steps) > ops.journal().depth()) {
    throw ProtocolError{"RANGE"};
  }
  const Snapshot saved = ops.journal().target(static_cast<size_t>(steps));
  ops.journal().rewind(static_cast<size_t>(steps));
  ops.registry().restore(saved);
  const Counts counts = ops.registry().counts();
  return {"ROLLBACK steps=" + to_string(steps) + " cars=" + to_string(counts.cars) +
          " tracks=" + to_string(counts.tracks) + " laps=" + to_string(counts.laps)};
}

vector<string> dispatch(const string &command, const PairMap &pairs, OperationEngine &ops) {
  if (command == "REGISTER") {
    return ops.handleRegister(pairs);
  }
  if (command == "TRACK") {
    return ops.handleTrack(pairs);
  }
  if (command == "LAP") {
    return ops.handleLap(pairs);
  }
  if (command == "FORM") {
    return ops.handleForm(pairs);
  }
  if (command == "RANK") {
    return handleRank(pairs, ops.registry());
  }
  if (command == "REPORT") {
    return handleReport(pairs, ops.registry());
  }
  if (command == "ROLLBACK") {
    return handleRollback(pairs, ops);
  }
  throw ProtocolError{"BAD_SYNTAX"};
}

}  // namespace

int main() {
  Registry registry;
  JournalLog journal;
  OperationEngine ops(registry, journal);
  string line;
  while (getline(cin, line)) {
    if (isBlank(line)) {
      continue;
    }
    string command;
    try {
      const PairMap pairs = decodeLine(line, command);
      if (command == "EXIT" || command == "QUIT") {
        return 0;
      }
      for (const string &rendered : dispatch(command, pairs, ops)) {
        cout << rendered << '\n';
      }
    } catch (const ProtocolError &error) {
      cout << "ERR " << error.code << '\n';
    }
  }
  return 0;
}

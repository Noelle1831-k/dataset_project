#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

struct Outcome {
  vector<string> lines;
  bool stop = false;
};

const vector<string> REGISTER_KEYS = {"id", "src", "dest", "freq", "size", "priority"};
const vector<string> FILTER_KEYS = {"freq", "dest", "status", "min_size", "max_size"};

string upper_verb(const string &text) {
  string verb = text;
  for (size_t i = 0; i < verb.size(); ++i) {
    if (verb[i] >= 'a' && verb[i] <= 'z') {
      verb[i] = static_cast<char>(verb[i] - 'a' + 'A');
    }
  }
  return verb;
}

Bounds decode_bounds(const Pairs &pairs) {
  Bounds bounds;
  auto freq = pairs.find("freq");
  if (freq != pairs.end()) {
    check_freq(freq->second);
    bounds.has_freq = true;
    bounds.freq = freq->second;
  }
  auto status = pairs.find("status");
  if (status != pairs.end()) {
    if (!valid_status(status->second)) {
      throw ProtocolError("BAD_STATUS");
    }
    bounds.has_status = true;
    bounds.status = status->second;
  }
  auto dest = pairs.find("dest");
  if (dest != pairs.end()) {
    bounds.has_dest = true;
    bounds.dest = dest->second;
  }
  auto min_size = pairs.find("min_size");
  if (min_size != pairs.end()) {
    bounds.has_min = true;
    bounds.min_size = parse_int(min_size->second, 0, 1000000, "BAD_SIZE");
  }
  auto max_size = pairs.find("max_size");
  if (max_size != pairs.end()) {
    bounds.has_max = true;
    bounds.max_size = parse_int(max_size->second, 0, 1000000, "BAD_SIZE");
  }
  if (bounds.has_min && bounds.has_max && bounds.min_size > bounds.max_size) {
    throw ProtocolError("BAD_SIZE");
  }
  return bounds;
}

Outcome dispatch(const vector<string> &tokens, Registry &registry, JournalLog &journal,
                 OperationEngine &engine) {
  Outcome outcome;
  string verb = upper_verb(tokens[0]);
  Pairs pairs = split_pairs(vector<string>(tokens.begin() + 1, tokens.end()));
  if (verb == "EXIT" || verb == "QUIT") {
    reject_unknown(pairs, {});
    outcome.stop = true;
    return outcome;
  }
  if (verb == "REGISTER") {
    require_keys(pairs, REGISTER_KEYS);
    reject_unknown(pairs, REGISTER_KEYS);
    outcome.lines = engine.register_job(pairs);
    return outcome;
  }
  if (verb == "UPDATE") {
    require_keys(pairs, {"id", "field", "value"});
    reject_unknown(pairs, {"id", "field", "value"});
    outcome.lines = engine.update_job(pairs);
    return outcome;
  }
  if (verb == "REMOVE") {
    require_keys(pairs, {"id"});
    reject_unknown(pairs, {"id"});
    outcome.lines = engine.remove_job(pairs);
    return outcome;
  }
  if (verb == "RUN") {
    require_keys(pairs, {"id", "result", "bytes"});
    reject_unknown(pairs, {"id", "result", "bytes"});
    outcome.lines = engine.run_job(pairs);
    return outcome;
  }
  if (verb == "ROLLBACK") {
    require_keys(pairs, {"steps"});
    reject_unknown(pairs, {"steps"});
    outcome.lines = engine.rollback_job(pairs);
    return outcome;
  }
  if (verb == "FILTER") {
    reject_unknown(pairs, FILTER_KEYS);
    Bounds bounds = decode_bounds(pairs);
    vector<Job> rows = filter_jobs(registry, bounds);
    outcome.lines.push_back("FILTER count=" + to_string(static_cast<i64>(rows.size())));
    for (const Job &job : rows) {
      outcome.lines.push_back(render_job(job));
    }
    return outcome;
  }
  if (verb == "LEADERBOARD") {
    require_keys(pairs, {"top"});
    reject_unknown(pairs, {"top"});
    i64 top = parse_int(pairs.at("top"), 1, 50, "BAD_TOP");
    vector<Job> rows = leaderboard(registry, top);
    outcome.lines.push_back("LEADERBOARD top=" + to_string(top));
    i64 position = 0;
    for (const Job &job : rows) {
      position += 1;
      outcome.lines.push_back(render_rank(position, job));
    }
    return outcome;
  }
  if (verb == "REPORT") {
    reject_unknown(pairs, {});
    outcome.lines = render_report(registry, journal);
    return outcome;
  }
  if (verb == "INSPECT") {
    require_keys(pairs, {"id"});
    reject_unknown(pairs, {"id"});
    Job job;
    Status found = registry.resolve(pairs.at("id"), job);
    if (found != Status::Ok) {
      throw ProtocolError("NOT_FOUND");
    }
    outcome.lines.push_back(render_inspect(job));
    return outcome;
  }
  throw ProtocolError("UNKNOWN_CMD");
}

}  // namespace

int main() {
  ios::sync_with_stdio(false);
  Registry registry;
  JournalLog journal;
  OperationEngine engine(&registry, &journal);
  string raw;
  while (getline(cin, raw)) {
    vector<string> tokens = tokenize(raw);
    if (tokens.empty()) {
      continue;
    }
    Outcome outcome;
    try {
      outcome = dispatch(tokens, registry, journal, engine);
    } catch (const ProtocolError &err) {
      cout << "ERR " << err.code << "\n";
      continue;
    }
    for (const string &line : outcome.lines) {
      cout << line << "\n";
    }
    if (outcome.stop) {
      break;
    }
  }
  return 0;
}

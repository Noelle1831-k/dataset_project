#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

static const vector<string> SORTS = {"id", "prob", "edge"};
static const vector<string> MODES = {"filter", "board", "report"};

static void only(const Tokens &tokens, const vector<string> &allowed) {
  for (const auto &entry : tokens) {
    if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
      throw ProtocolError("BAD_ARG");
    }
  }
}

static string target_id(const Tokens &tokens) {
  auto found = tokens.find("id");
  if (found == tokens.end()) throw ProtocolError("BAD_ARG");
  return parse_text(found->second);
}

vector<string> OperationEngine::register_match(const Tokens &tokens) {
  const Match match = build_match(tokens);
  if (repository_.contains(match.id)) throw ProtocolError("DUPLICATE");
  journal_.capture(repository_.snapshot());
  repository_.add(match);
  return {"OK REGISTER id=" + match.id + " total=" + to_string(repository_.size())};
}

vector<string> OperationEngine::update(const Tokens &tokens) {
  const string id = target_id(tokens);
  Tokens fields;
  for (const auto &entry : tokens) {
    if (entry.first != "id") fields[entry.first] = entry.second;
  }
  if (fields.empty()) throw ProtocolError("BAD_ARG");
  const Match &current = repository_.get(id);
  if (current.status == "SETTLED") throw ProtocolError("CONFLICT");
  const string incoming = fields.count("status") != 0 ? fields.at("status") : current.status;
  if (incoming != "OPEN" && incoming != "VOID" && incoming != "SETTLED") {
    throw ProtocolError("BAD_ARG");
  }
  if (incoming == "SETTLED" && current.status != "OPEN") throw ProtocolError("CONFLICT");
  const Match revised = apply_fields(current, fields);
  journal_.capture(repository_.snapshot());
  const Match updated = repository_.replace(revised);
  return {"OK UPDATE id=" + updated.id + " status=" + updated.status +
          " rev=" + to_string(updated.revision)};
}

vector<string> OperationEngine::remove(const Tokens &tokens) {
  const string id = target_id(tokens);
  repository_.get(id);
  journal_.capture(repository_.snapshot());
  repository_.remove(id);
  return {"OK REMOVE id=" + id + " total=" + to_string(repository_.size())};
}

vector<string> OperationEngine::evaluate(const Tokens &tokens) {
  only(tokens, {"id", "stake"});
  const Match &match = repository_.get(target_id(tokens));
  const auto stake_it = tokens.find("stake");
  const i64 stake = parse_int(stake_it == tokens.end() ? "100" : stake_it->second, 0, 100000);
  const Probabilities probs = model_probabilities(match);
  const EdgeSet values = edges(match);
  const string pick = recommended(match);
  i64 selected = values.home;
  if (pick == "DRAW") selected = values.draw;
  else if (pick == "AWAY") selected = values.away;
  return {"OK EVAL id=" + match.id + " home=" + to_string(probs.home) +
          " draw=" + to_string(probs.draw) + " away=" + to_string(probs.away) +
          " pick=" + pick + " edge=" + to_string(selected) + " stake=" + to_string(stake)};
}

vector<string> OperationEngine::query(const Tokens &tokens) {
  const auto mode_it = tokens.find("mode");
  const string mode = parse_choice(mode_it == tokens.end() ? "filter" : mode_it->second, MODES);
  if (mode == "report") {
    only(tokens, {"mode"});
    if (repository_.size() == 0) throw ProtocolError("EMPTY");
    return {render_report(summarize(repository_.all()))};
  }
  if (mode == "board") {
    only(tokens, {"mode", "league", "k"});
    optional<string> league;
    if (tokens.count("league") != 0) league = parse_text(tokens.at("league"));
    const auto k_it = tokens.find("k");
    const i64 k = parse_int(k_it == tokens.end() ? "5" : k_it->second, 1, 10);
    const vector<Match> rows = leaderboard(repository_.all(), league, k);
    vector<string> lines;
    for (size_t index = 0; index < rows.size(); ++index) {
      lines.push_back("ROW rank=" + to_string(index + 1) + " id=" + rows[index].id +
                      " edge=" + to_string(top_edge(rows[index])) +
                      " prob=" + to_string(top_probability(rows[index])));
    }
    lines.push_back("OK QUERY count=" + to_string(rows.size()));
    return lines;
  }
  only(tokens, {"mode", "league", "status", "sort", "limit"});
  optional<string> league;
  optional<string> status;
  if (tokens.count("league") != 0) league = parse_text(tokens.at("league"));
  if (tokens.count("status") != 0) status = parse_choice(tokens.at("status"), {"OPEN", "VOID", "SETTLED"});
  const auto sort_it = tokens.find("sort");
  const string sort = parse_choice(sort_it == tokens.end() ? "id" : sort_it->second, SORTS);
  const auto limit_it = tokens.find("limit");
  const i64 limit = parse_int(limit_it == tokens.end() ? "64" : limit_it->second, 1, 64);
  const vector<Match> rows = filter_records(repository_.all(), league, status, sort, limit);
  vector<string> lines;
  for (const Match &match : rows) {
    lines.push_back(render_filter_row(match, top_probability(match), top_edge(match)));
  }
  lines.push_back("OK QUERY count=" + to_string(rows.size()));
  return lines;
}

vector<string> OperationEngine::rollback(const Tokens &tokens) {
  only(tokens, {"steps"});
  const auto steps_it = tokens.find("steps");
  const i64 steps = parse_int(steps_it == tokens.end() ? "1" : steps_it->second, 1, 32);
  const RewindResult result = journal_.rewind(steps);
  repository_.restore(result.state);
  return {"OK ROLLBACK steps=" + to_string(result.actual) +
          " total=" + to_string(repository_.size())};
}
}  // namespace engine

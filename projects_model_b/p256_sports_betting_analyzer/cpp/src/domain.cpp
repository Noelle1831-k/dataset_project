#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

static const vector<string> REQUIRED_KEYS = {"id", "league", "home", "away", "hr", "ar", "ho", "do", "ao"};

Match build_match(const Tokens &tokens) {
  if (tokens.size() != REQUIRED_KEYS.size()) throw ProtocolError("BAD_ARG");
  for (const string &key : REQUIRED_KEYS) {
    if (tokens.count(key) == 0) throw ProtocolError("BAD_ARG");
  }
  Match match;
  match.id = parse_text(tokens.at("id"));
  match.league = parse_text(tokens.at("league"));
  match.home = parse_text(tokens.at("home"));
  match.away = parse_text(tokens.at("away"));
  match.home_rating = parse_int(tokens.at("hr"), 0, 100);
  match.away_rating = parse_int(tokens.at("ar"), 0, 100);
  match.odds_home = parse_int(tokens.at("ho"), 101, 1000);
  match.odds_draw = parse_int(tokens.at("do"), 101, 1000);
  match.odds_away = parse_int(tokens.at("ao"), 101, 1000);
  match.status = "OPEN";
  match.revision = 1;
  return match;
}

Match apply_fields(const Match &match, const Tokens &tokens) {
  if (tokens.count("id") != 0) throw ProtocolError("BAD_ARG");
  Match updated = match;
  for (const auto &entry : tokens) {
    const string &key = entry.first;
    const string &value = entry.second;
    if (key == "hr") updated.home_rating = parse_int(value, 0, 100);
    else if (key == "ar") updated.away_rating = parse_int(value, 0, 100);
    else if (key == "ho") updated.odds_home = parse_int(value, 101, 1000);
    else if (key == "do") updated.odds_draw = parse_int(value, 101, 1000);
    else if (key == "ao") updated.odds_away = parse_int(value, 101, 1000);
    else if (key == "league") updated.league = parse_text(value);
    else if (key == "status") {
      if (value != "OPEN" && value != "VOID" && value != "SETTLED") {
        throw ProtocolError("BAD_ARG");
      }
      updated.status = value;
    } else throw ProtocolError("BAD_ARG");
  }
  updated.revision += 1;
  return updated;
}

Probabilities model_probabilities(const Match &match) {
  const i64 strength = match.home_rating - match.away_rating;
  vector<i64> values = {5000 + strength * 35, 2600 - std::llabs(strength) * 10};
  values.push_back(10000 - values[0] - values[1]);
  for (i64 &value : values) value = max<i64>(800, min<i64>(7200, value));
  i64 total = values[0] + values[1] + values[2];
  Probabilities result;
  result.home = values[0] * 10000 / total;
  result.draw = values[1] * 10000 / total;
  result.away = values[2] * 10000 / total;
  result.away += 10000 - (result.home + result.draw + result.away);
  return result;
}

i64 implied_probability(i64 odds) { return 1000000 / odds; }

EdgeSet edges(const Match &match) {
  const Probabilities probs = model_probabilities(match);
  EdgeSet result;
  result.home = probs.home - implied_probability(match.odds_home);
  result.draw = probs.draw - implied_probability(match.odds_draw);
  result.away = probs.away - implied_probability(match.odds_away);
  return result;
}

string recommended(const Match &match) {
  const EdgeSet values = edges(match);
  vector<i64> candidates = {values.home, values.draw, values.away};
  int best = 0;
  if (candidates[1] > candidates[best]) best = 1;
  if (candidates[2] > candidates[best]) best = 2;
  static const vector<string> labels = {"HOME", "DRAW", "AWAY"};
  return labels[static_cast<size_t>(best)];
}
}  // namespace engine

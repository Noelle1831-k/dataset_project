#include "app.hpp"

using namespace std;

Plan select_plan(Store &state, const Athlete &athlete, int budget) {
  Plan plan;
  plan.secs = 0;
  plan.value = 0;
  vector<Exercise *> items = exercises_of(state, athlete.sport);
  if (items.empty()) {
    return plan;
  }
  vector<int> dp(static_cast<size_t>(budget + 1), 0);
  vector<vector<unsigned char> > choice;
  choice.assign(items.size(), vector<unsigned char>(static_cast<size_t>(budget + 1), 0));
  for (size_t idx = 0; idx < items.size(); idx += 1) {
    int weight = items[idx]->secs;
    int value = items[idx]->load * 100 + items[idx]->secs / 10;
    for (int cap = budget; cap >= weight; cap -= 1) {
      int candidate = dp[static_cast<size_t>(cap - weight)] + value;
      if (candidate > dp[static_cast<size_t>(cap)]) {
        dp[static_cast<size_t>(cap)] = candidate;
        choice[idx][static_cast<size_t>(cap)] = 1;
      }
    }
  }
  int cap = budget;
  for (int idx = static_cast<int>(items.size()) - 1; idx >= 0; idx -= 1) {
    if (choice[static_cast<size_t>(idx)][static_cast<size_t>(cap)] != 0) {
      plan.ids.push_back(items[static_cast<size_t>(idx)]->eid);
      cap -= items[static_cast<size_t>(idx)]->secs;
    }
  }
  reverse(plan.ids.begin(), plan.ids.end());
  for (size_t index = 0; index < plan.ids.size(); index += 1) {
    Exercise *exercise = get_exercise(state, plan.ids[index]);
    if (exercise != NULL) {
      plan.secs += exercise->secs;
    }
  }
  plan.value = dp[static_cast<size_t>(budget)];
  return plan;
}

static bool better_score(const pair<int, string> &left, const pair<int, string> &right) {
  if (left.first != right.first) {
    return left.first > right.first;
  }
  return left.second < right.second;
}

vector<pair<int, string> > rank_scores(Store &state, const string &sport, int limit) {
  vector<pair<int, string> > scores;
  vector<Athlete *> candidates = athletes_of(state, sport);
  for (size_t index = 0; index < candidates.size(); index += 1) {
    vector<Injury *> injuries = injuries_of(state, candidates[index]->aid);
    pair<int, string> entry(score_of(*candidates[index], injuries), candidates[index]->aid);
    scores.push_back(entry);
  }
  sort(scores.begin(), scores.end(), better_score);
  if (static_cast<int>(scores.size()) > limit) {
    scores.resize(static_cast<size_t>(limit));
  }
  return scores;
}

string rank_line(Store &state, const vector<string> &tokens) {
  if (tokens.size() != 3) {
    return "ERR ARG";
  }
  int limit = 0;
  if (!is_name(tokens[1]) || !parse_int(tokens[2], 1, 100, limit)) {
    return "ERR ARG";
  }
  vector<pair<int, string> > scores = rank_scores(state, tokens[1], limit);
  string joined;
  if (scores.empty()) {
    joined = "-";
  } else {
    for (size_t index = 0; index < scores.size(); index += 1) {
      if (index > 0) {
        joined += ",";
      }
      joined += scores[index].second + ":" + to_string(scores[index].first);
    }
  }
  return "RANK " + tokens[1] + " " + to_string(scores.size()) + " " + joined;
}

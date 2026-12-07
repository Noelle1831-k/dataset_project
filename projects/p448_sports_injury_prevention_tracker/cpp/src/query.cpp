#include "app.hpp"

using namespace std;

string status_line(Store &state, const vector<string> &tokens) {
  if (tokens.size() != 2) {
    return "ERR ARG";
  }
  if (!is_name(tokens[1])) {
    return "ERR ARG";
  }
  Athlete *athlete = get_athlete(state, tokens[1]);
  if (athlete == NULL) {
    return "ERR NOENT";
  }
  vector<Injury *> injuries = injuries_of(state, athlete->aid);
  Summary summary = summarize(injuries);
  int score = score_of(*athlete, injuries);
  return "STATUS " + athlete->aid + " " + athlete->name + " " + athlete->sport + " " +
         to_string(athlete->age) + " " + to_string(athlete->level) + " " +
         to_string(summary.count) + " " + to_string(summary.avg_sev) + " " +
         to_string(summary.days) + " " + to_string(summary.avg_rec) + " " + to_string(score);
}

string list_athletes(Store &state, const vector<string> &tokens) {
  if (tokens.size() < 2 || tokens.size() > 3) {
    return "ERR ARG";
  }
  if (!is_name(tokens[1])) {
    return "ERR ARG";
  }
  int min_level = 0;
  if (tokens.size() == 3) {
    if (!parse_int(tokens[2], 1, 5, min_level)) {
      return "ERR ARG";
    }
  }
  vector<string> chosen;
  vector<Athlete *> candidates = athletes_of(state, tokens[1]);
  for (size_t index = 0; index < candidates.size(); index += 1) {
    if (min_level > 0 && candidates[index]->level < min_level) {
      continue;
    }
    chosen.push_back(candidates[index]->aid);
  }
  return "LIST " + tokens[1] + " " + to_string(chosen.size()) + " " + join_ids(chosen);
}

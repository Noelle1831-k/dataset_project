#include "common.h"

static int64_t abs_diff(int64_t left, int64_t right) {
  return left >= right ? left - right : right - left;
}

const char *dom_status_name(MatchStatus status) {
  if (status == MATCH_PREDICTED) {
    return "PREDICTED";
  }
  if (status == MATCH_RESOLVED) {
    return "RESOLVED";
  }
  return "PENDING";
}

void dom_build(Match *match, const char *mid, const char *sport, const char *home, const char *away) {
  memset(match, 0, sizeof(Match));
  snprintf(match->mid, ID_CAP, "%s", mid);
  snprintf(match->sport, SPORT_CAP, "%s", sport);
  snprintf(match->home, TEAM_CAP, "%s", home);
  snprintf(match->away, TEAM_CAP, "%s", away);
  match->status = MATCH_PENDING;
}

Probability dom_probabilities(const Match *match) {
  Probability result;
  int64_t values[3];
  const char *names[3] = {"HOME", "DRAW", "AWAY"};

  memset(&result, 0, sizeof(result));
  const int64_t home_strength = match->form_home * 2 + match->advantage + match->h2h;
  const int64_t away_strength = match->form_away * 2 + (FORM_MAX - match->h2h);
  const int64_t total = home_strength + away_strength + DRAW_WEIGHT;
  result.home = (home_strength * BASIS) / total;
  result.away = (away_strength * BASIS) / total;
  result.draw = BASIS - result.home - result.away;
  values[0] = result.home;
  values[1] = result.draw;
  values[2] = result.away;
  snprintf(result.pick, PICK_CAP, "%s", names[0]);
  result.confidence = values[0];
  for (int i = 1; i < 3; ++i) {
    if (values[i] > result.confidence) {
      snprintf(result.pick, PICK_CAP, "%s", names[i]);
      result.confidence = values[i];
    }
  }
  return result;
}

void dom_apply_prediction(Match *match) {
  Probability result = dom_probabilities(match);

  match->p_home = result.home;
  match->p_draw = result.draw;
  match->p_away = result.away;
  snprintf(match->pick, PICK_CAP, "%s", result.pick);
  match->confidence = result.confidence;
  match->status = MATCH_PREDICTED;
}

const char *dom_outcome_of(int64_t goals_home, int64_t goals_away) {
  if (goals_home > goals_away) {
    return "HOME";
  }
  if (goals_home < goals_away) {
    return "AWAY";
  }
  return "DRAW";
}

int64_t dom_score_against(const Match *match, const char *outcome, int64_t *hit) {
  int64_t actual_home = 0;
  int64_t actual_draw = 0;
  int64_t actual_away = 0;

  if (strcmp(outcome, "HOME") == 0) {
    actual_home = BASIS;
  } else if (strcmp(outcome, "DRAW") == 0) {
    actual_draw = BASIS;
  } else {
    actual_away = BASIS;
  }
  const int64_t distance = abs_diff(match->p_home, actual_home)
      + abs_diff(match->p_draw, actual_draw) + abs_diff(match->p_away, actual_away);
  *hit = strcmp(match->pick, outcome) == 0 ? 1 : 0;
  return BASIS - distance / 2;
}

bool dom_is_consistent(const Match *match) {
  if (match->form_home < 0 || match->form_home > FORM_MAX) {
    return false;
  }
  if (match->form_away < 0 || match->form_away > FORM_MAX) {
    return false;
  }
  if (match->advantage < 0 || match->advantage > ADVANTAGE_MAX) {
    return false;
  }
  if (match->h2h < 0 || match->h2h > FORM_MAX) {
    return false;
  }
  if (match->status == MATCH_PENDING) {
    return true;
  }
  return match->p_home + match->p_draw + match->p_away == BASIS;
}

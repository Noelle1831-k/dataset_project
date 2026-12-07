#include "common.h"

static const char *REQUIRED_KEYS[] = {"id", "league", "home", "away", "hr", "ar", "ho", "do", "ao"};
static const char *STATUS_VALUES[] = {"OPEN", "VOID", "SETTLED"};

StatusCode dom_build_match(const TokenMap *tokens, Match *out) {
  if (tokens->count != 9) return ST_BAD_ARG;
  for (int i = 0; i < 9; ++i) {
    if (!lex_has(tokens, REQUIRED_KEYS[i])) return ST_BAD_ARG;
  }
  memset(out, 0, sizeof(*out));
  StatusCode status = lex_parse_text(lex_get(tokens, "id"), out->id);
  if (status == ST_OK) status = lex_parse_text(lex_get(tokens, "league"), out->league);
  if (status == ST_OK) status = lex_parse_text(lex_get(tokens, "home"), out->home);
  if (status == ST_OK) status = lex_parse_text(lex_get(tokens, "away"), out->away);
  if (status == ST_OK) status = lex_parse_int(lex_get(tokens, "hr"), 0, 100, &out->home_rating);
  if (status == ST_OK) status = lex_parse_int(lex_get(tokens, "ar"), 0, 100, &out->away_rating);
  if (status == ST_OK) status = lex_parse_int(lex_get(tokens, "ho"), 101, 1000, &out->odds_home);
  if (status == ST_OK) status = lex_parse_int(lex_get(tokens, "do"), 101, 1000, &out->odds_draw);
  if (status == ST_OK) status = lex_parse_int(lex_get(tokens, "ao"), 101, 1000, &out->odds_away);
  if (status != ST_OK) return status;
  strcpy(out->status, "OPEN");
  out->revision = 1;
  return ST_OK;
}

StatusCode dom_apply_fields(const Match *match, const TokenMap *tokens, Match *out) {
  if (lex_has(tokens, "id")) return ST_BAD_ARG;
  *out = *match;
  for (int i = 0; i < tokens->count; ++i) {
    const char *key = tokens->items[i].key;
    const char *value = tokens->items[i].value;
    StatusCode status = ST_OK;
    if (strcmp(key, "hr") == 0) status = lex_parse_int(value, 0, 100, &out->home_rating);
    else if (strcmp(key, "ar") == 0) status = lex_parse_int(value, 0, 100, &out->away_rating);
    else if (strcmp(key, "ho") == 0) status = lex_parse_int(value, 101, 1000, &out->odds_home);
    else if (strcmp(key, "do") == 0) status = lex_parse_int(value, 101, 1000, &out->odds_draw);
    else if (strcmp(key, "ao") == 0) status = lex_parse_int(value, 101, 1000, &out->odds_away);
    else if (strcmp(key, "league") == 0) status = lex_parse_text(value, out->league);
    else if (strcmp(key, "status") == 0) {
      int choice = lex_choice_index(value, STATUS_VALUES, 3);
      if (choice < 0) status = ST_BAD_ARG;
      else strcpy(out->status, STATUS_VALUES[choice]);
    } else {
      return ST_BAD_ARG;
    }
    if (status != ST_OK) return status;
  }
  out->revision += 1;
  return ST_OK;
}

void dom_probabilities(const Match *match, int64_t out[3]) {
  int64_t strength = match->home_rating - match->away_rating;
  out[0] = 5000 + strength * 35;
  out[1] = 2600 - llabs(strength) * 10;
  out[2] = 10000 - out[0] - out[1];
  for (int i = 0; i < 3; ++i) {
    if (out[i] < 800) out[i] = 800;
    if (out[i] > 7200) out[i] = 7200;
  }
  int64_t total = out[0] + out[1] + out[2];
  for (int i = 0; i < 3; ++i) out[i] = out[i] * 10000 / total;
  out[2] += 10000 - (out[0] + out[1] + out[2]);
}

int64_t dom_implied_probability(int64_t odds) { return 1000000 / odds; }

void dom_edges(const Match *match, int64_t out[3]) {
  int64_t probs[3];
  int64_t odds[3] = {match->odds_home, match->odds_draw, match->odds_away};
  dom_probabilities(match, probs);
  for (int i = 0; i < 3; ++i) out[i] = probs[i] - dom_implied_probability(odds[i]);
}

const char *dom_recommended(const Match *match) {
  int64_t values[3];
  dom_edges(match, values);
  int best = 0;
  if (values[1] > values[best]) best = 1;
  if (values[2] > values[best]) best = 2;
  static const char *labels[] = {"HOME", "DRAW", "AWAY"};
  return labels[best];
}

#include "common.h"

#include <stdarg.h>

void out_reset(Output *out, bool ok) {
  out->count = 0;
  out->ok = ok;
}

void out_line(Output *out, const char *format, ...) {
  va_list args;

  if (out->count >= MAX_LINES) {
    return;
  }
  va_start(args, format);
  vsnprintf(out->lines[out->count], LINE_CAP, format, args);
  va_end(args);
  out->count += 1;
}

void out_error(Output *out, const char *code) {
  out_reset(out, false);
  out_line(out, "ERR %s", code);
}

void ops_register(Registry *reg, const Command *command, Output *out) {
  char sport[SPORT_CAP];
  Match match;

  if (!lex_arity_ok(command, 4)) {
    out_error(out, "SYNTAX");
    return;
  }
  if (!lex_valid_id(command->args[0]) || !lex_valid_team(command->args[2])
      || !lex_valid_team(command->args[3])) {
    out_error(out, "SYNTAX");
    return;
  }
  if (!lex_decode_sport(command->args[1], sport, SPORT_CAP)) {
    out_error(out, "UNKNOWN_SPORT");
    return;
  }
  dom_build(&match, command->args[0], sport, command->args[2], command->args[3]);
  if (!reg_add(reg, &match)) {
    out_error(out, "DUPLICATE_ID");
    return;
  }
  out_reset(out, true);
  out_line(out, "OK REGISTER %s", command->args[0]);
}

void ops_feature(Registry *reg, const Command *command, Output *out) {
  const int64_t lows[4] = {0, 0, 0, 0};
  const int64_t highs[4] = {FORM_MAX, FORM_MAX, ADVANTAGE_MAX, FORM_MAX};
  int64_t values[4];
  Match *match = NULL;

  if (!lex_arity_ok(command, 5)) {
    out_error(out, "SYNTAX");
    return;
  }
  match = reg_find(reg, command->args[0]);
  if (match == NULL) {
    out_error(out, "NOT_FOUND");
    return;
  }
  if (match->status == MATCH_RESOLVED) {
    out_error(out, "ALREADY_RESOLVED");
    return;
  }
  for (int i = 0; i < 4; ++i) {
    const char *code = NULL;
    if (!lex_bounded_int(command->args[i + 1], lows[i], highs[i], &values[i], &code)) {
      out_error(out, code);
      return;
    }
  }
  match->form_home = values[0];
  match->form_away = values[1];
  match->advantage = values[2];
  match->h2h = values[3];
  if (match->status != MATCH_PENDING) {
    dom_apply_prediction(match);
  }
  out_reset(out, true);
  out_line(out, "OK FEATURE %s", match->mid);
}

void ops_predict(Registry *reg, const Command *command, Output *out) {
  Match *match = NULL;

  if (!lex_arity_ok(command, 1)) {
    out_error(out, "SYNTAX");
    return;
  }
  match = reg_find(reg, command->args[0]);
  if (match == NULL) {
    out_error(out, "NOT_FOUND");
    return;
  }
  if (match->status == MATCH_RESOLVED) {
    out_error(out, "ALREADY_RESOLVED");
    return;
  }
  dom_apply_prediction(match);
  out_reset(out, true);
  met_prediction_line(match, out);
}

void ops_result(Registry *reg, const Command *command, Output *out) {
  int64_t goals_home = 0;
  int64_t goals_away = 0;
  const char *code = NULL;
  Match *match = NULL;

  if (!lex_arity_ok(command, 3)) {
    out_error(out, "SYNTAX");
    return;
  }
  match = reg_find(reg, command->args[0]);
  if (match == NULL) {
    out_error(out, "NOT_FOUND");
    return;
  }
  if (match->status == MATCH_PENDING) {
    out_error(out, "NOT_PREDICTED");
    return;
  }
  if (match->status == MATCH_RESOLVED) {
    out_error(out, "ALREADY_RESOLVED");
    return;
  }
  if (!lex_bounded_int(command->args[1], 0, 99, &goals_home, &code)) {
    out_error(out, code);
    return;
  }
  if (!lex_bounded_int(command->args[2], 0, 99, &goals_away, &code)) {
    out_error(out, code);
    return;
  }
  match->goals_home = goals_home;
  match->goals_away = goals_away;
  snprintf(match->outcome, OUTCOME_CAP, "%s", dom_outcome_of(goals_home, goals_away));
  match->score = dom_score_against(match, match->outcome, &match->hit);
  match->status = MATCH_RESOLVED;
  out_reset(out, true);
  met_result_line(match, out);
}

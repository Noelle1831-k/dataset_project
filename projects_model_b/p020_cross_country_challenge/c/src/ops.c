#include "common.h"

StatusCode ops_register(Registry *reg, Journal *journal, const Line *line,
                        char *out, size_t cap) {
  StatusCode status = lex_arity(line, 5);
  if (status != ST_OK) {
    snprintf(out, cap, "%s", lex_status_text(status));
    return status;
  }
  char cls[8];
  snprintf(cls, sizeof(cls), "%s", line->args[1]);
  lex_lower(cls);
  if (!lex_valid_id(line->args[0])) {
    snprintf(out, cap, "%s", lex_status_text(ST_BAD_ARG));
    return ST_BAD_ARG;
  }
  if (reg_at_limit(reg)) {
    snprintf(out, cap, "%s", lex_status_text(ST_LIMIT));
    return ST_LIMIT;
  }
  if (reg_find(reg, line->args[0]) >= 0) {
    snprintf(out, cap, "%s", lex_status_text(ST_DUP));
    return ST_DUP;
  }
  int64_t power = 0;
  int64_t grip = 0;
  int64_t durability = 0;
  if (!lex_parse_int(line->args[2], 0, 100, &power) ||
      !lex_parse_int(line->args[3], 0, 100, &grip) ||
      !lex_parse_int(line->args[4], 0, 100, &durability)) {
    snprintf(out, cap, "%s", lex_status_text(ST_BAD_ARG));
    return ST_BAD_ARG;
  }
  Vehicle vehicle;
  status = dom_build(line->args[0], cls, (int)power, (int)grip, (int)durability,
                     &vehicle);
  if (status != ST_OK) {
    snprintf(out, cap, "%s", lex_status_text(status));
    return status;
  }
  jrn_record(journal, "REGISTER", reg);
  reg_add(reg, &vehicle);
  snprintf(out, cap, "OK REGISTER vid=%s class=%s power=%" PRId64
                     " grip=%" PRId64 " durability=%" PRId64,
           line->args[0], cls, power, grip, durability);
  return ST_OK;
}

StatusCode ops_tune(Registry *reg, Journal *journal, const Line *line, char *out,
                    size_t cap) {
  StatusCode status = lex_arity(line, 3);
  if (status != ST_OK) {
    snprintf(out, cap, "%s", lex_status_text(status));
    return status;
  }
  int index = reg_find(reg, line->args[0]);
  if (index < 0) {
    snprintf(out, cap, "%s", lex_status_text(ST_NOT_FOUND));
    return ST_NOT_FOUND;
  }
  int64_t dp = 0;
  int64_t dg = 0;
  if (!lex_parse_int(line->args[1], -MAX_DELTA, MAX_DELTA, &dp) ||
      !lex_parse_int(line->args[2], -MAX_DELTA, MAX_DELTA, &dg)) {
    snprintf(out, cap, "%s", lex_status_text(ST_BAD_ARG));
    return ST_BAD_ARG;
  }
  int power = dom_clamp_attr(reg->vehicles[index].power + (int)dp);
  int grip = dom_clamp_attr(reg->vehicles[index].grip + (int)dg);
  jrn_record(journal, "TUNE", reg);
  reg_retune(reg, line->args[0], power, grip);
  snprintf(out, cap, "OK TUNE vid=%s power=%d grip=%d", line->args[0], power, grip);
  return ST_OK;
}

StatusCode ops_run(Registry *reg, Journal *journal, const Line *line, char *out,
                   size_t cap) {
  StatusCode status = lex_arity(line, 2);
  if (status != ST_OK) {
    snprintf(out, cap, "%s", lex_status_text(status));
    return status;
  }
  char stage[8];
  snprintf(stage, sizeof(stage), "%s", line->args[1]);
  lex_lower(stage);
  int index = reg_find(reg, line->args[0]);
  if (index < 0) {
    snprintf(out, cap, "%s", lex_status_text(ST_NOT_FOUND));
    return ST_NOT_FOUND;
  }
  if (reg_result_limit(reg)) {
    snprintf(out, cap, "%s", lex_status_text(ST_LIMIT));
    return ST_LIMIT;
  }
  int64_t time = dom_race_time(&reg->vehicles[index], stage);
  if (time < 0) {
    snprintf(out, cap, "%s", lex_status_text(ST_BAD_ARG));
    return ST_BAD_ARG;
  }
  int64_t previous = 0;
  bool has_previous = reg_best_time(reg, line->args[0], stage, &previous);
  int improved = (!has_previous || time < previous) ? 1 : 0;
  jrn_record(journal, "RUN", reg);
  reg_add_result(reg, line->args[0], stage, time);
  snprintf(out, cap, "OK RUN vid=%s stage=%s time=%" PRId64 " best=%d",
           line->args[0], stage, time, improved);
  return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *journal, const Line *line,
                        char *out, size_t cap) {
  StatusCode status = lex_arity(line, 1);
  if (status != ST_OK) {
    snprintf(out, cap, "%s", lex_status_text(status));
    return status;
  }
  int64_t count = 0;
  if (!lex_parse_int(line->args[0], 1, 1000, &count)) {
    snprintf(out, cap, "%s", lex_status_text(ST_BAD_ARG));
    return ST_BAD_ARG;
  }
  int reverted = 0;
  status = jrn_revert(journal, reg, count, &reverted);
  if (status != ST_OK) {
    snprintf(out, cap, "%s", lex_status_text(status));
    return status;
  }
  snprintf(out, cap, "OK ROLLBACK reverted=%d journal=%d", reverted,
           jrn_size(journal));
  return ST_OK;
}

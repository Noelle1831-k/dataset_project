#include "common.h"

static void print_line(const char *text) {
  printf("%s\n", text);
}

static void cmd_state(Registry *reg, const Line *line) {
  if (line->argc != 1) {
    print_line(lex_status_text(ST_SYNTAX));
    return;
  }
  int index = reg_find(reg, line->args[0]);
  if (index < 0) {
    print_line(lex_status_text(ST_NOT_FOUND));
    return;
  }
  char text[256];
  dom_render_vehicle(&reg->vehicles[index], text, sizeof(text));
  print_line(text);
  const char *stages[DOM_STAGE_COUNT];
  int stage_count = reg_rig_stages(reg, line->args[0], stages, DOM_STAGE_COUNT);
  for (int i = 0; i < stage_count; i++) {
    int64_t best = 0;
    reg_best_time(reg, line->args[0], stages[i], &best);
    printf("BEST stage=%s time=%" PRId64 "\n", stages[i], best);
  }
  const RunRecord *runs[MAX_RESULTS];
  int run_count = srch_scan_rig(reg, line->args[0], runs, MAX_RESULTS);
  int64_t best = (run_count == 0) ? 0 : runs[0]->time;
  printf("TOTAL races=%d best_time=%" PRId64 "\n", run_count, best);
}

static void cmd_board(Registry *reg, const Line *line) {
  if (line->argc != 2) {
    print_line(lex_status_text(ST_SYNTAX));
    return;
  }
  char stage[8];
  snprintf(stage, sizeof(stage), "%s", line->args[0]);
  lex_lower(stage);
  if (!dom_known_stage(stage)) {
    print_line(lex_status_text(ST_BAD_ARG));
    return;
  }
  int64_t limit = 0;
  if (!lex_parse_int(line->args[1], 1, BOARD_MAX, &limit)) {
    print_line(lex_status_text(ST_BAD_ARG));
    return;
  }
  const RunRecord *ranks[MAX_RESULTS];
  int count = srch_leaderboard(reg, stage, limit, ranks, MAX_RESULTS);
  printf("BOARD stage=%s k=%" PRId64 "\n", stage, limit);
  for (int i = 0; i < count; i++) {
    printf("RANK %d vid=%s time=%" PRId64 "\n", i + 1, ranks[i]->vid,
           ranks[i]->time);
  }
  printf("BOARD END n=%d\n", count);
}

static void cmd_filter(Registry *reg, const Line *line) {
  if (line->argc != 2) {
    print_line(lex_status_text(ST_SYNTAX));
    return;
  }
  char cls[8];
  snprintf(cls, sizeof(cls), "%s", line->args[0]);
  lex_lower(cls);
  if (strcmp(cls, "all") != 0 && !dom_known_class(cls)) {
    print_line(lex_status_text(ST_BAD_ARG));
    return;
  }
  int64_t ceiling = 0;
  if (!lex_parse_int(line->args[1], 0, FILTER_MAX_TIME, &ceiling)) {
    print_line(lex_status_text(ST_BAD_ARG));
    return;
  }
  const RunRecord *hits[MAX_RESULTS];
  int count = srch_filter(reg, cls, ceiling, hits, MAX_RESULTS);
  printf("FILTER class=%s max_time=%" PRId64 "\n", cls, ceiling);
  for (int i = 0; i < count; i++) {
    printf("HIT vid=%s stage=%s time=%" PRId64 "\n", hits[i]->vid,
           hits[i]->stage, hits[i]->time);
  }
  printf("FILTER END n=%d\n", count);
}

static void cmd_report(Registry *reg, const Line *line) {
  if (line->argc != 0) {
    print_line(lex_status_text(ST_SYNTAX));
    return;
  }
  MetStats stats;
  if (!met_summarize(reg, &stats)) {
    print_line(lex_status_text(ST_EMPTY));
    return;
  }
  char text[256];
  met_render_stats(&stats, reg->vehicle_count, text, sizeof(text));
  print_line(text);
  const RunRecord *winners[DOM_STAGE_COUNT];
  int count = srch_best_by_stage(reg, winners, DOM_STAGE_COUNT);
  for (int i = 0; i < count; i++) {
    printf("BEST stage=%s vid=%s time=%" PRId64 "\n", winners[i]->stage,
           winners[i]->vid, winners[i]->time);
  }
}

static bool dispatch(Registry *reg, Journal *journal, const Line *line) {
  const char *verb = line->verb;
  if (strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0) {
    return true;
  }
  if (strcmp(verb, "STATE") == 0) {
    cmd_state(reg, line);
    return false;
  }
  if (strcmp(verb, "BOARD") == 0) {
    cmd_board(reg, line);
    return false;
  }
  if (strcmp(verb, "FILTER") == 0) {
    cmd_filter(reg, line);
    return false;
  }
  if (strcmp(verb, "REPORT") == 0) {
    cmd_report(reg, line);
    return false;
  }
  char out[256];
  out[0] = '\0';
  StatusCode status = ST_SYNTAX;
  if (strcmp(verb, "REGISTER") == 0) {
    status = ops_register(reg, journal, line, out, sizeof(out));
  } else if (strcmp(verb, "TUNE") == 0) {
    status = ops_tune(reg, journal, line, out, sizeof(out));
  } else if (strcmp(verb, "RUN") == 0) {
    status = ops_run(reg, journal, line, out, sizeof(out));
  } else if (strcmp(verb, "ROLLBACK") == 0) {
    status = ops_rollback(reg, journal, line, out, sizeof(out));
  } else {
    snprintf(out, sizeof(out), "%s", lex_status_text(ST_SYNTAX));
  }
  (void)status;
  if (out[0] != '\0') {
    print_line(out);
  }
  return false;
}

int main(void) {
  Registry *reg = (Registry *)malloc(sizeof(Registry));
  Journal *journal = (Journal *)malloc(sizeof(Journal));
  if (reg == NULL || journal == NULL) {
    free(reg);
    free(journal);
    return 0;
  }
  reg_init(reg);
  jrn_init(journal);
  char buffer[MAX_LINE];
  while (fgets(buffer, (int)sizeof(buffer), stdin) != NULL) {
    Line line;
    if (lex_parse(buffer, &line) < 0) {
      continue;
    }
    if (dispatch(reg, journal, &line)) {
      break;
    }
  }
  free(reg);
  free(journal);
  return 0;
}

#include "common.h"

static const Match *g_rows[MAX_MATCHES];

static void run_filter(const Registry *reg, const Command *command, Output *out) {
  char sport[SPORT_CAP];
  int64_t minimum = 0;
  const char *code = NULL;
  int count = 0;

  if (!lex_arity_ok(command, 2)) {
    out_error(out, "SYNTAX");
    return;
  }
  if (!lex_decode_sport(command->args[0], sport, SPORT_CAP)) {
    out_error(out, "UNKNOWN_SPORT");
    return;
  }
  if (!lex_bounded_int(command->args[1], 0, BASIS, &minimum, &code)) {
    out_error(out, code);
    return;
  }
  srch_filter(reg, sport, minimum, g_rows, MAX_MATCHES, &count);
  out_reset(out, true);
  out_line(out, "FILTER %s %" PRId64 " COUNT=%d", sport, minimum, count);
  for (int i = 0; i < count; ++i) {
    out_line(out, "%s %" PRId64, g_rows[i]->mid, g_rows[i]->p_home);
  }
}

static void run_leaderboard(const Registry *reg, const Command *command, Output *out) {
  int64_t limit = 0;
  const char *code = NULL;
  int count = 0;

  if (!lex_arity_ok(command, 1)) {
    out_error(out, "SYNTAX");
    return;
  }
  if (!lex_bounded_int(command->args[0], 1, 1000, &limit, &code)) {
    out_error(out, code);
    return;
  }
  srch_leaderboard(reg, limit, g_rows, MAX_MATCHES, &count);
  out_reset(out, true);
  out_line(out, "LEADERBOARD %" PRId64, limit);
  for (int i = 0; i < count; ++i) {
    out_line(out, "%d %s %" PRId64 " %" PRId64, i + 1, g_rows[i]->mid,
             g_rows[i]->score, g_rows[i]->hit);
  }
}

static void run_report(const Registry *reg, const Command *command, Output *out) {
  Match *match = NULL;

  if (!lex_arity_ok(command, 1)) {
    out_error(out, "SYNTAX");
    return;
  }
  match = reg_find((Registry *)reg, command->args[0]);
  if (match == NULL) {
    out_error(out, "NOT_FOUND");
    return;
  }
  out_reset(out, true);
  met_report_lines(match, out);
}

static void run_rollback(Registry *reg, Journal *journal, const Command *command, Output *out) {
  int64_t steps = 0;
  int64_t restored = 0;
  const char *code = NULL;

  if (!lex_arity_ok(command, 1)) {
    out_error(out, "SYNTAX");
    return;
  }
  if (!lex_bounded_int(command->args[0], 1, 1000, &steps, &code)) {
    out_error(out, code);
    return;
  }
  if (!jrn_rollback(journal, reg, steps, &restored)) {
    out_error(out, "NO_HISTORY");
    return;
  }
  out_reset(out, true);
  out_line(out, "OK ROLLBACK %" PRId64 " RESTORED=%" PRId64, steps, restored);
}

static void route(Registry *reg, Journal *journal, const Command *command, Output *out, bool *stop) {
  *stop = false;
  if (strcmp(command->verb, "EXIT") == 0 || strcmp(command->verb, "QUIT") == 0) {
    *stop = true;
    if (command->count > 0) {
      out_error(out, "SYNTAX");
    } else {
      out_reset(out, true);
    }
    return;
  }
  if (strcmp(command->verb, "STATS") == 0) {
    if (command->count > 0) {
      out_error(out, "SYNTAX");
      return;
    }
    out_reset(out, true);
    met_stats_lines(reg, out);
    return;
  }
  if (strcmp(command->verb, "FILTER") == 0) {
    run_filter(reg, command, out);
    return;
  }
  if (strcmp(command->verb, "LEADERBOARD") == 0) {
    run_leaderboard(reg, command, out);
    return;
  }
  if (strcmp(command->verb, "REPORT") == 0) {
    run_report(reg, command, out);
    return;
  }
  if (strcmp(command->verb, "ROLLBACK") == 0) {
    run_rollback(reg, journal, command, out);
    return;
  }
  if (strcmp(command->verb, "REGISTER") == 0) {
    ops_register(reg, command, out);
  } else if (strcmp(command->verb, "FEATURE") == 0) {
    ops_feature(reg, command, out);
  } else if (strcmp(command->verb, "PREDICT") == 0) {
    ops_predict(reg, command, out);
  } else if (strcmp(command->verb, "RESULT") == 0) {
    ops_result(reg, command, out);
  } else {
    out_error(out, "UNKNOWN_COMMAND");
    return;
  }
  if (out->ok) {
    jrn_record(journal, reg);
  }
}

int main(void) {
  Registry registry;
  Journal journal;
  Output out;
  char line[1024];
  bool stop = false;

  out.count = 0;
  out.ok = true;
  if (reg_init(&registry, 32) != ST_OK) {
    return 0;
  }
  jrn_init(&journal, &registry);
  while (!stop && fgets(line, (int)sizeof(line), stdin) != NULL) {
    Command command;
    if (!lex_tokenize(line, &command)) {
      continue;
    }
    route(&registry, &journal, &command, &out, &stop);
    for (int i = 0; i < out.count; ++i) {
      fputs(out.lines[i], stdout);
      fputc('\n', stdout);
    }
  }
  jrn_free(&journal);
  reg_free(&registry);
  return 0;
}

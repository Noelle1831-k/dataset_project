#include "common.h"

static const char *MODE_KEYS[] = {"mode"};
static const char *TOP_KEYS[] = {"mode", "kind", "limit", "sort"};

static const char *report_command(Ops *ops, Journal *journal, const Tokens *tokens) {
  const char *mode = lex_get(tokens, "mode");
  if (mode == NULL) return "MISSING";
  if (strcmp(mode, "state") == 0 || strcmp(mode, "stats") == 0) {
    const char *err = lex_only(tokens, MODE_KEYS, 1);
    if (err != NULL) return err;
    if (strcmp(mode, "state") == 0) {
      const State *state = &ops->state;
      printf("STATE budget=%" PRId64 " target=%" PRId64 " reputation=%" PRId64 " ticks=%" PRId64 " facilities=%zu guests=%" PRId64 " revenue=%" PRId64 " version=%d status=%s\n",
             state->budget, state->target, state->reputation, state->ticks, reg_count(&ops->registry),
             state->guests, state->revenue, jrn_version(journal), dom_status(state));
    } else {
      char line[320];
      met_format(&ops->registry, line, sizeof(line));
      printf("%s\n", line);
    }
    return NULL;
  }
  if (strcmp(mode, "top") == 0) {
    const char *err = lex_only(tokens, TOP_KEYS, 4);
    if (err != NULL) return err;
    const char *kind = lex_get(tokens, "kind");
    const char *sort_key = lex_get(tokens, "sort");
    if (kind == NULL) kind = "all";
    if (sort_key == NULL) sort_key = "appeal";
    if (!srch_valid_kind(kind)) return "KIND";
    if (!srch_valid_sort(sort_key)) return "ARG";
    const char *limit_text = lex_get(tokens, "limit");
    int64_t limit = 3;
    if (limit_text != NULL && (err = lex_int(limit_text, 0, 100, &limit)) != NULL) return err;
    Facility rows[MAX_FACILITIES];
    int count = srch_select(&ops->registry, kind, sort_key, limit, rows);
    printf("TOP n=%d\n", count);
    for (int i = 0; i < count; ++i) {
      printf("FACILITY rank=%d id=%s kind=%s appeal=%" PRId64 " capacity=%" PRId64 " cost=%" PRId64 "\n",
             i + 1, rows[i].id, rows[i].kind, rows[i].appeal, rows[i].capacity, rows[i].cost);
    }
    return NULL;
  }
  return "ARG";
}

int main(void) {
  Ops ops;
  Journal journal;
  Tokens tokens;
  char line[512];
  char out[320];
  ops.ready = false;
  reg_init(&ops.registry);
  jrn_init(&journal);
  while (fgets(line, sizeof(line), stdin) != NULL) {
    const char *err = lex_parse(line, &tokens);
    if (err != NULL) { printf("ERR %s\n", err); continue; }
    if (tokens.cmd[0] == '\0') continue;
    if (strcmp(tokens.cmd, "EXIT") == 0 || strcmp(tokens.cmd, "QUIT") == 0) {
      if (tokens.n != 0) { printf("ERR ARG\n"); continue; }
      break;
    }
    if (strcmp(tokens.cmd, "INIT") == 0) {
      err = ops_init(&ops, &tokens, out, sizeof(out));
      if (err != NULL) { printf("ERR %s\n", err); continue; }
      if (!jrn_reset(&journal, &ops.state, &ops.registry)) { printf("ERR FULL\n"); ops.ready = false; continue; }
      printf("%s\n", out);
      continue;
    }
    if (!ops.ready) { printf("ERR INIT\n"); continue; }
    if (strcmp(tokens.cmd, "REPORT") == 0) err = report_command(&ops, &journal, &tokens);
    else if (strcmp(tokens.cmd, "ROLLBACK") == 0) err = ops_rollback(&ops, &journal, &tokens, out, sizeof(out));
    else if (strcmp(tokens.cmd, "BUILD") == 0) err = ops_build(&ops, &tokens, out, sizeof(out));
    else if (strcmp(tokens.cmd, "UPDATE") == 0) err = ops_update(&ops, &tokens, out, sizeof(out));
    else if (strcmp(tokens.cmd, "REMOVE") == 0) err = ops_remove(&ops, &tokens, out, sizeof(out));
    else if (strcmp(tokens.cmd, "TICK") == 0) err = ops_tick(&ops, &tokens, out, sizeof(out));
    else { printf("ERR UNKNOWN\n"); continue; }
    if (err != NULL) { printf("ERR %s\n", err); continue; }
    if (strcmp(tokens.cmd, "BUILD") == 0 || strcmp(tokens.cmd, "UPDATE") == 0 ||
        strcmp(tokens.cmd, "REMOVE") == 0 || strcmp(tokens.cmd, "TICK") == 0) {
      if (!jrn_record(&journal, &ops.state, &ops.registry)) { printf("ERR FULL\n"); continue; }
    }
    if (strcmp(tokens.cmd, "REPORT") != 0) printf("%s\n", out);
  }
  jrn_dispose(&journal);
  return 0;
}

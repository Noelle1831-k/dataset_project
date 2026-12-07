#include "common.h"

static bool run_line(const char *line, Registry *reg, Journal *journal, Out *out) {
  char verb[MAX_VAL];
  RawList raw;
  FieldMap fields;
  lex_tokenize(line, verb, sizeof(verb), &raw);
  if (verb[0] == '\0') return false;
  if (lex_collect(&raw, &fields) != ST_OK) {
    out_add(out, "ERR %s", dom_status_code(ST_SYNTAX));
    return false;
  }
  if (strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0) return true;
  if (strcmp(verb, "REGISTER") == 0) {
    ops_register(reg, journal, &fields, out);
  } else if (strcmp(verb, "UPDATE") == 0) {
    ops_update(reg, journal, &fields, out);
  } else if (strcmp(verb, "REMOVE") == 0) {
    ops_remove(reg, journal, &fields, out);
  } else if (strcmp(verb, "ROLLBACK") == 0) {
    ops_rollback(reg, journal, &fields, out);
  } else if (strcmp(verb, "FILTER") == 0) {
    srch_filter(reg, &fields, out);
  } else if (strcmp(verb, "LEADERBOARD") == 0) {
    srch_leaderboard(reg, &fields, out);
  } else if (strcmp(verb, "REPORT") == 0) {
    met_report(reg, &fields, out);
  } else if (strcmp(verb, "INSPECT") == 0) {
    met_inspect(reg, &fields, out);
  } else {
    out_add(out, "ERR %s", dom_status_code(ST_UNKNOWN));
  }
  return false;
}

int main(void) {
  static Registry registry;
  static Journal journal;
  static Out out;
  char buffer[1024];
  char trimmed[1024];
  reg_init(&registry);
  jrn_init(&journal);
  while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
    lex_trim(buffer, trimmed, sizeof(trimmed));
    if (trimmed[0] == '\0') continue;
    out_reset(&out);
    bool stop = run_line(trimmed, &registry, &journal, &out);
    for (int i = 0; i < out.n; i += 1) {
      printf("%s\n", out.lines[i]);
    }
    if (stop) break;
  }
  return 0;
}

#include "common.h"

/* Command router and stdin -> stdout line loop. */

static bool line_is_blank(const char *line) {
  /* A line is blank when it holds only ASCII whitespace. */
  size_t k;
  for (k = 0; line[k] != '\0'; k++) {
    if (line[k] != ' ' && line[k] != '\t' && line[k] != '\r' &&
        line[k] != '\n') {
      return false;
    }
  }
  return true;
}

static bool verb_is_exit(const char *verb) {
  /* Exit aliases accepted at any point in the stream. */
  return strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0 ||
         strcmp(verb, "EOF") == 0;
}

static StatusCode handle_inspect(Registry *reg, const Fields *fields, Out *out,
                                 Err *err) {
  /* Resolve an identifier and render its detail block. */
  int index = reg_find(reg, fld_get(fields, "id", ""));
  if (index < 0) {
    *err = "NOT_FOUND";
    return ST_NOT_FOUND;
  }
  return met_inspect(&reg->items[index], out);
}

StatusCode main_dispatch(Registry *reg, Journal *journal, const char *verb,
                         const Fields *fields, Out *out, Err *err) {
  /* Table-and-branch router over the seven domain verbs. */
  if (strcmp(verb, "REGISTER") == 0) {
    return ops_register(reg, journal, fields, out, err);
  }
  if (strcmp(verb, "UPDATE") == 0) {
    return ops_update(reg, journal, fields, out, err);
  }
  if (strcmp(verb, "REMOVE") == 0) {
    return ops_remove(reg, journal, fields, out, err);
  }
  if (strcmp(verb, "ROLLBACK") == 0) {
    return ops_rollback(reg, journal, fields, out, err);
  }
  if (strcmp(verb, "FILTER") == 0) {
    return srch_filter(reg, fields, out, err);
  }
  if (strcmp(verb, "LEADERBOARD") == 0) {
    return srch_leaderboard(reg, fields, out, err);
  }
  if (strcmp(verb, "REPORT") == 0) {
    return met_report(reg, out);
  }
  if (strcmp(verb, "INSPECT") == 0) {
    return handle_inspect(reg, fields, out, err);
  }
  *err = "BAD_COMMAND";
  return ST_BAD_ARG;
}

int main(void) {
  /* Read commands until EOF or an exit verb, flushing each block. */
  static Registry registry;
  static Journal journal;
  char line[512];
  char verb[32];
  Fields fields;
  Out out;
  reg_init(&registry);
  jrn_init(&journal);
  while (fgets(line, sizeof(line), stdin) != NULL) {
    int i;
    Err err = NULL;
    if (line_is_blank(line)) {
      continue;
    }
    if (lex_parse(line, verb, sizeof(verb), &fields, &err) != ST_OK) {
      printf("ERR %s\n", err);
      continue;
    }
    if (verb_is_exit(verb)) {
      break;
    }
    out_init(&out);
    if (main_dispatch(&registry, &journal, verb, &fields, &out, &err) != ST_OK) {
      printf("ERR %s\n", err);
      continue;
    }
    for (i = 0; i < out.count; i++) {
      printf("%s\n", out.rows[i]);
    }
    fflush(stdout);
  }
  return 0;
}

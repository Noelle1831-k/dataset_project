#include "common.h"

static int same_word(const char *left, const char *right) {
  size_t width = strlen(left);
  if (width != strlen(right)) return 0;
  for (size_t index = 0; index < width; index++) {
    if (toupper((unsigned char)left[index]) != toupper((unsigned char)right[index])) return 0;
  }
  return 1;
}

static void release_lines(char **lines, int count) {
  if (lines == NULL) return;
  for (int index = 0; index < count; index++) free(lines[index]);
  free(lines);
}

static int dispatch(const Tokens *tokens, Registry *reg, Journal *journal,
                    char ***lines, int *count, int *stop) {
  *stop = 0;
  if (same_word(tokens->items[0], "EXIT") || same_word(tokens->items[0], "QUIT")) {
    if (tokens->count != 1) { lex_set_error("ARG_COUNT"); return ST_BAD_ARG; }
    *stop = 1;
    return ST_OK;
  }
  Tokens args;
  args.count = tokens->count - 1;
  for (int index = 0; index < args.count; index++) {
    snprintf(args.items[index], BK_TOKEN_LEN, "%s", tokens->items[index + 1]);
  }
  if (same_word(tokens->items[0], "INIT")) return ops_init(reg, journal, &args, lines, count);
  if (same_word(tokens->items[0], "BUILD")) return ops_build(reg, journal, &args, lines, count);
  if (same_word(tokens->items[0], "RECRUIT")) return ops_recruit(reg, journal, &args, lines, count);
  if (same_word(tokens->items[0], "RAID")) return ops_raid(reg, journal, &args, lines, count);
  if (same_word(tokens->items[0], "ROLLBACK")) return ops_rollback(reg, journal, &args, lines, count);
  if (same_word(tokens->items[0], "INSPECT")) return ops_inspect(reg, &args, lines, count);
  if (same_word(tokens->items[0], "REPORT")) return ops_report(reg, journal, &args, lines, count);
  lex_set_error("CMD");
  return ST_BAD_ARG;
}

int cli_run(FILE *input, FILE *output) {
  Registry registry;
  Journal journal;
  reg_init(&registry);
  jrn_init(&journal);
  char raw[1024];
  while (fgets(raw, sizeof(raw), input) != NULL) {
    Tokens tokens;
    lex_tokenize(raw, &tokens);
    if (tokens.count == 0) continue;
    char **lines = NULL;
    int count = 0;
    int stop = 0;
    int status = dispatch(&tokens, &registry, &journal, &lines, &count, &stop);
    if (status != ST_OK) {
      fprintf(output, "ERR %s\n", g_error[0] == '\0' ? "INTERNAL" : g_error);
      release_lines(lines, count);
      continue;
    }
    for (int index = 0; index < count; index++) {
      fprintf(output, "%s\n", lines[index]);
    }
    release_lines(lines, count);
    if (stop) break;
  }
  jrn_free(&journal);
  return 0;
}

int main(void) {
  return cli_run(stdin, stdout);
}

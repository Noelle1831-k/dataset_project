#include "common.h"

static OpsEngine g_engine;
static OutLines g_out;
static SrchResult g_filter;
static SrchRank g_rank;

static const char *cli_dispatch(const char *head, char tokens[][LEX_TOKEN_MAX],
                                int count)
{
  LexFields fields;
  const char *err = lex_fields(tokens, count, &fields);
  if (err != NULL) {
    return err;
  }
  met_out_reset(&g_out);
  if (strcmp(head, "REGISTER") == 0) {
    return ops_register(&g_engine, &fields, &g_out);
  }
  if (strcmp(head, "INVEST") == 0) {
    return ops_invest(&g_engine, &fields, &g_out);
  }
  if (strcmp(head, "PLAN") == 0) {
    return ops_plan(&g_engine, &fields, &g_out);
  }
  if (strcmp(head, "ROLLBACK") == 0) {
    return ops_rollback(&g_engine, &fields, &g_out);
  }
  if (strcmp(head, "FILTER") == 0) {
    err = srch_filter(&g_engine.registry, &fields, &g_filter);
    if (err != NULL) {
      return err;
    }
    return met_render_filter(&g_filter, &g_out);
  }
  if (strcmp(head, "LEADERBOARD") == 0) {
    err = srch_rank(&g_engine.registry, &fields, &g_rank);
    if (err != NULL) {
      return err;
    }
    return met_render_rank(&g_rank, &g_out);
  }
  if (strcmp(head, "REPORT") == 0) {
    return met_render_report(&g_engine.registry, &fields, &g_out);
  }
  return "UNKNOWN_CMD";
}

int main(void)
{
  char line[LEX_LINE_MAX];
  char head[LEX_WORD_MAX];
  char tokens[LEX_MAX_FIELDS][LEX_TOKEN_MAX];
  ops_init(&g_engine);
  while (fgets(line, sizeof(line), stdin) != NULL) {
    int count = 0;
    bool blank = true;
    for (const char *scan = line; *scan != '\0'; scan++) {
      if (!isspace((unsigned char)*scan)) {
        blank = false;
        break;
      }
    }
    if (blank) {
      continue;
    }
    const char *err = lex_split(line, head, tokens, &count);
    if (err != NULL) {
      printf("ERR %s\n", err);
      continue;
    }
    if (strcmp(head, "EXIT") == 0 || strcmp(head, "QUIT") == 0) {
      break;
    }
    err = cli_dispatch(head, tokens, count);
    if (err != NULL) {
      printf("ERR %s\n", err);
      continue;
    }
    for (int index = 0; index < g_out.count; index++) {
      printf("%s\n", g_out.lines[index]);
    }
  }
  return 0;
}

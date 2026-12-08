#include "common.h"

static void main_error(const char *code) {
  printf("ERR %s\n", code);
}

static void main_leaderboard(Registry *registry, const Fields *fields) {
  static const char *const allowed[] = {"k", "min"};
  if (!lex_reject_unknown(fields, allowed, 2)) {
    main_error("SYNTAX");
    return;
  }
  int64_t limit = 0;
  const char *err = NULL;
  if (!ops_field_int(fields, "k", TOPK_MIN, TOPK_MAX, &limit, &err)) {
    main_error(err);
    return;
  }
  int64_t floor = DAMAGE_MIN;
  const char *text = NULL;
  if (lex_require_field(fields, "min", &text)) {
    if (!lex_decode_range(text, DAMAGE_MIN, DAMAGE_MAX, &floor, &err)) {
      main_error(err);
      return;
    }
  }
  Hero *selected[MAX_HEROES];
  const int count = srch_top_heroes(registry, limit, floor, selected, MAX_HEROES);
  char lines[MAX_HEROES + 1][MAX_LINE_LEN];
  const int used = met_render_leaderboard(selected, count, lines, MAX_HEROES + 1);
  for (int i = 0; i < used; i++) {
    printf("%s\n", lines[i]);
  }
}

static void main_report(Registry *registry, Journal *journal, const Fields *fields) {
  static const char *const allowed[] = {"vid"};
  if (!lex_reject_unknown(fields, allowed, 1)) {
    main_error("SYNTAX");
    return;
  }
  const char *vid = NULL;
  char out[MAX_LINE_LEN];
  if (!lex_require_field(fields, "vid", &vid)) {
    met_render_report(registry, journal, out, sizeof(out));
    printf("%s\n", out);
    return;
  }
  if (!lex_valid_id(vid)) {
    main_error("SYNTAX");
    return;
  }
  Villain *villain = reg_find_villain(registry, vid);
  if (villain == NULL) {
    main_error("NO_VILLAIN");
    return;
  }
  met_render_villain(villain, out, sizeof(out));
  printf("%s\n", out);
}

static int main_dispatch(Registry *registry, Journal *journal, const char *line) {
  char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
  const int count = lex_tokenize(line, tokens, MAX_TOKENS);
  if (count <= 0) {
    return 0;
  }
  if (strcmp(tokens[0], "EXIT") == 0 || strcmp(tokens[0], "QUIT") == 0) {
    return 1;
  }
  Fields fields;
  const char *err = NULL;
  if (!lex_decode_kv(tokens + 1, count - 1, &fields, &err)) {
    main_error(err);
    return 0;
  }
  if (strcmp(tokens[0], "ROSTER") == 0) {
    ops_roster(registry, &fields);
  } else if (strcmp(tokens[0], "SUMMON") == 0) {
    ops_summon(registry, &fields);
  } else if (strcmp(tokens[0], "STRIKE") == 0) {
    ops_strike(registry, journal, &fields);
  } else if (strcmp(tokens[0], "ROLLBACK") == 0) {
    ops_rollback(registry, journal, &fields);
  } else if (strcmp(tokens[0], "LEADERBOARD") == 0) {
    main_leaderboard(registry, &fields);
  } else if (strcmp(tokens[0], "REPORT") == 0) {
    main_report(registry, journal, &fields);
  } else {
    main_error("CMD");
  }
  return 0;
}

int main(void) {
  static Registry registry;
  static Journal journal;
  reg_init(&registry);
  memset(&journal, 0, sizeof(journal));
  char line[MAX_INPUT_LEN];
  while (fgets(line, sizeof(line), stdin) != NULL) {
    if (main_dispatch(&registry, &journal, line)) {
      break;
    }
  }
  return 0;
}

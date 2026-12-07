#include "common.h"

static void ops_commit(OpsEngine *engine) {
  DomClass snap[MAX_CLASSES];
  int n = reg_snapshot(&engine->registry, snap, MAX_CLASSES);
  engine->version += 1;
  jrn_push(&engine->journal, snap, n);
}

static void ops_alert(const DomClass *item) {
  if (strcmp(dom_status(item), "HOT") == 0) {
    printf("ALERT id=%s status=HOT\n", item->id);
  }
}

void ops_init(OpsEngine *engine) {
  memset(engine, 0, sizeof *engine);
  reg_init(&engine->registry);
  jrn_init(&engine->journal);
}

void ops_dispose(OpsEngine *engine) {
  reg_free(&engine->registry);
  jrn_free(&engine->journal);
}

void ops_register(OpsEngine *engine, const Lexed *in) {
  const char *cid = in->args[0];
  char style[LEX_TOKEN_MAX];
  int64_t level = 0;
  int64_t fee = 0;
  const char *err;
  DomClass item;
  snprintf(style, sizeof style, "%s", in->args[1]);
  lex_upper(style);
  if (!lex_valid_id(cid)) {
    printf("ERR ARG_TYPE\n");
    return;
  }
  if (reg_find(&engine->registry, cid) != NULL) {
    printf("ERR DUP_ID\n");
    return;
  }
  if (!dom_style_ok(style)) {
    printf("ERR ARG_RANGE\n");
    return;
  }
  err = lex_parse_int(in->args[2], 1, 5, &level);
  if (err != NULL) {
    printf("ERR %s\n", err);
    return;
  }
  err = lex_parse_int(in->args[3], 0, 1000000, &fee);
  if (err != NULL) {
    printf("ERR %s\n", err);
    return;
  }
  if (reg_count(&engine->registry) >= MAX_CLASSES) {
    printf("ERR CAPACITY\n");
    return;
  }
  dom_init(&item, cid, style, level, fee);
  reg_insert(&engine->registry, &item);
  ops_commit(engine);
  printf("OK REGISTER id=%s score=%" PRId64 " status=%s\n",
         cid, dom_score(&item), dom_status(&item));
  ops_alert(&item);
}

void ops_update(OpsEngine *engine, const Lexed *in) {
  DomClass *item = reg_find(&engine->registry, in->args[0]);
  char field[LEX_TOKEN_MAX];
  int64_t low = 0;
  int64_t high = 0;
  int64_t value = 0;
  const char *err;
  if (item == NULL) {
    printf("ERR NOT_FOUND\n");
    return;
  }
  snprintf(field, sizeof field, "%s", in->args[1]);
  lex_upper(field);
  if (!dom_field_ok(field) || !dom_bounds(field, &low, &high)) {
    printf("ERR BAD_FIELD\n");
    return;
  }
  err = lex_parse_int(in->args[2], low, high, &value);
  if (err != NULL) {
    printf("ERR %s\n", err);
    return;
  }
  if (strcmp(field, "LEVEL") == 0) {
    item->level = value;
  } else if (strcmp(field, "FEE") == 0) {
    item->fee = value;
  } else if (strcmp(field, "ENROLLED") == 0) {
    item->enrolled = value;
  } else {
    item->rating = value;
  }
  ops_commit(engine);
  printf("OK UPDATE id=%s field=%s value=%" PRId64 " score=%" PRId64 " status=%s\n",
         in->args[0], field, value, dom_score(item), dom_status(item));
  ops_alert(item);
}

void ops_remove(OpsEngine *engine, const Lexed *in) {
  DomClass dropped;
  if (!reg_remove(&engine->registry, in->args[0], &dropped)) {
    printf("ERR NOT_FOUND\n");
    return;
  }
  ops_commit(engine);
  printf("OK REMOVE id=%s remaining=%d\n", in->args[0], reg_count(&engine->registry));
}

void ops_rollback(OpsEngine *engine, const Lexed *in) {
  DomClass restored[MAX_CLASSES];
  int64_t steps = 0;
  int count = 0;
  const char *err = lex_parse_int(in->args[0], 1, 1000000, &steps);
  if (err != NULL) {
    printf("ERR %s\n", err);
    return;
  }
  if (!jrn_rewind(&engine->journal, steps, restored, &count)) {
    printf("ERR NO_HISTORY\n");
    return;
  }
  reg_restore(&engine->registry, restored, count);
  printf("OK ROLLBACK steps=%" PRId64 " remaining=%d\n", steps, count);
}

void ops_filter(OpsEngine *engine, const Lexed *in) {
  DomClass ordered[MAX_CLASSES];
  DomClass hits[MAX_CLASSES];
  char style[LEX_TOKEN_MAX];
  char buf[320];
  int64_t min_level = 0;
  int64_t max_fee = 0;
  int n;
  int m;
  int i;
  const char *err;
  snprintf(style, sizeof style, "%s", in->args[0]);
  lex_upper(style);
  if (strcmp(style, "*") != 0 && !dom_style_ok(style)) {
    printf("ERR ARG_RANGE\n");
    return;
  }
  err = lex_parse_int(in->args[1], 0, 5, &min_level);
  if (err != NULL) {
    printf("ERR %s\n", err);
    return;
  }
  err = lex_parse_int(in->args[2], 0, 1000000, &max_fee);
  if (err != NULL) {
    printf("ERR %s\n", err);
    return;
  }
  n = reg_ordered(&engine->registry, ordered, MAX_CLASSES);
  m = srch_filter(ordered, n, style, min_level, max_fee, hits);
  printf("OK FILTER count=%d\n", m);
  for (i = 0; i < m; ++i) {
    met_format_class(&hits[i], buf, sizeof buf);
    printf("%s\n", buf);
  }
}

void ops_leaderboard(OpsEngine *engine, const Lexed *in) {
  DomClass ordered[MAX_CLASSES];
  DomClass ranked[MAX_CLASSES];
  char buf[320];
  int64_t top = 0;
  int n;
  int m;
  int i;
  const char *err = lex_parse_int(in->args[0], 1, 100, &top);
  if (err != NULL) {
    printf("ERR %s\n", err);
    return;
  }
  n = reg_ordered(&engine->registry, ordered, MAX_CLASSES);
  m = srch_leaderboard(ordered, n, (int)top, ranked);
  printf("OK LEADERBOARD count=%d\n", m);
  for (i = 0; i < m; ++i) {
    met_format_rank(i + 1, &ranked[i], buf, sizeof buf);
    printf("%s\n", buf);
  }
}

void ops_report(OpsEngine *engine, const Lexed *in) {
  DomClass ordered[MAX_CLASSES];
  MetStats stats;
  char buf[320];
  int n;
  (void)in;
  n = reg_ordered(&engine->registry, ordered, MAX_CLASSES);
  met_analyze(ordered, n, &stats);
  met_format_report(&stats, buf, sizeof buf);
  printf("%s\n", buf);
}

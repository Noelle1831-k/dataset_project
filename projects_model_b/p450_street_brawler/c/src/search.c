#include "common.h"

static int score_order(const void *left, const void *right) {
  const Fighter *a = (const Fighter *)left;
  const Fighter *b = (const Fighter *)right;
  if (a->score != b->score) return a->score > b->score ? -1 : 1;
  return strcmp(a->id, b->id);
}

static int hp_order(const void *left, const void *right) {
  const Fighter *a = (const Fighter *)left;
  const Fighter *b = (const Fighter *)right;
  if (a->hp != b->hp) return a->hp > b->hp ? -1 : 1;
  return strcmp(a->id, b->id);
}

static int id_order(const void *left, const void *right) {
  const Fighter *a = (const Fighter *)left;
  const Fighter *b = (const Fighter *)right;
  return strcmp(a->id, b->id);
}

StatusCode srch_report(Arena *arena, const ParsedLine *line) {
  static const char *allowed[] = {"id", "scope", "sort", "limit"};
  StatusCode status = lex_require_keys(line, allowed, 4, NULL, 0);
  char scope[VALUE_CAP], sort_key[VALUE_CAP];
  int64_t limit = 0;
  if (status != ST_OK) return status;
  if ((status = lex_read_text(line, "scope", 0, "all", scope, sizeof(scope))) != ST_OK) return status;
  if ((status = lex_read_text(line, "sort", 0, "id", sort_key, sizeof(sort_key))) != ST_OK) return status;
  if (strcmp(scope, "all") != 0 && strcmp(scope, "active") != 0 && strcmp(scope, "ko") != 0) return ST_BAD_ARG;
  if (strcmp(sort_key, "id") != 0 && strcmp(sort_key, "score") != 0 && strcmp(sort_key, "hp") != 0) return ST_BAD_ARG;
  if ((status = lex_read_int(line, "limit", 1, 32, 0, 32, &limit)) != ST_OK) return status;
  Fighter all[MAX_FIGHTERS], selected[MAX_FIGHTERS], summary[MAX_FIGHTERS];
  int total = reg_all(&arena->registry, all);
  int count = 0;
  if (lex_has_key(line, "id")) {
    if (lex_has_key(line, "scope") || lex_has_key(line, "sort") || lex_has_key(line, "limit")) return ST_BAD_ARG;
    char id[ID_CAP];
    if ((status = lex_read_text(line, "id", 1, "", id, sizeof(id))) != ST_OK) return status;
    if ((status = lex_validate_id(id)) != ST_OK) return status;
    Fighter *one = reg_find(&arena->registry, id);
    if (one == NULL) return ST_NOT_FOUND;
    selected[0] = *one;
    count = 1;
    snprintf(scope, sizeof(scope), "id");
  } else {
    for (int i = 0; i < total; ++i) {
      if (strcmp(scope, "all") == 0 || dom_status_name(all[i].status) == NULL ||
          strcmp(dom_status_name(all[i].status), scope) == 0) {
        selected[count++] = all[i];
      }
    }
  }
  if (strcmp(sort_key, "score") == 0) {
    qsort(selected, (size_t)count, sizeof(Fighter), score_order);
  } else if (strcmp(sort_key, "hp") == 0) {
    qsort(selected, (size_t)count, sizeof(Fighter), hp_order);
  } else {
    qsort(selected, (size_t)count, sizeof(Fighter), id_order);
  }
  memcpy(summary, selected, (size_t)count * sizeof(Fighter));
  int shown = count;
  if (shown > (int)limit) shown = (int)limit;
  printf("REPORT count=%d scope=%s sort=%s\n", shown, scope, sort_key);
  char text[256];
  for (int i = 0; i < shown; ++i) {
    dom_fighter_line(&selected[i], text, sizeof(text));
    printf("%s\n", text);
  }
  met_summary_line(summary, count, text, sizeof(text));
  printf("%s\n", text);
  return ST_OK;
}

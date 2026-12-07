#include "app.h"

static void print_show(const Item *item) {
  printf("SHOW %d KIND=%s SIZE=%lld HASH=%s SCORE=%d STATUS=%s TAMPERED=%d ALERTS=%d\n",
         item->id, item->kind, item->size, item->hash, item->score,
         item->status, item->tampered, item->alerts);
}

void cmd_show(char tokens[][MAX_TOKEN], int count, Store *store) {
  if (count != 1) {
    printf("ERR SYNTAX\n");
    return;
  }
  long long id_value = 0;
  ParseStatus status = parse_bounded(tokens[0], 1, 9999, &id_value);
  if (status == PARSE_SYNTAX) {
    printf("ERR SYNTAX\n");
    return;
  }
  if (status == PARSE_RANGE) {
    printf("ERR ARG\n");
    return;
  }
  Item *item = find_item(store, (int)id_value);
  if (item == NULL) {
    printf("ERR NOT_FOUND\n");
    return;
  }
  print_show(item);
}

static int scope_ok(const char *token) {
  return token_eq_ci(token, "ALL") || token_eq_ci(token, "FILE") ||
         token_eq_ci(token, "APP") || token_eq_ci(token, "SYS");
}

static int item_matches(const Item *item, const char *scope, int min_score) {
  if (!token_eq_ci(scope, "ALL") && !token_eq_ci(scope, item->kind)) {
    return 0;
  }
  return item->score >= min_score;
}

void cmd_list(char tokens[][MAX_TOKEN], int count, Store *store) {
  if (count != 2) {
    printf("ERR SYNTAX\n");
    return;
  }
  if (!scope_ok(tokens[0])) {
    printf("ERR ARG\n");
    return;
  }
  long long minimum = 0;
  ParseStatus status = parse_bounded(tokens[1], 0, 100, &minimum);
  if (status == PARSE_SYNTAX) {
    printf("ERR SYNTAX\n");
    return;
  }
  if (status == PARSE_RANGE) {
    printf("ERR RANGE\n");
    return;
  }
  Item *rows[10000];
  char scope[MAX_KIND];
  strncpy(scope, tokens[0], MAX_KIND - 1);
  scope[MAX_KIND - 1] = '\0';
  int total = collect_items(store, rows);
  int matched = 0;
  for (int i = 0; i < total; i += 1) {
    if (item_matches(rows[i], scope, (int)minimum)) {
      matched += 1;
    }
  }
  printf("LIST %d\n", matched);
  for (int i = 0; i < total; i += 1) {
    if (item_matches(rows[i], scope, (int)minimum)) {
      printf("ITEM %d %s %d %s\n", rows[i]->id, rows[i]->kind, rows[i]->score, rows[i]->status);
    }
  }
}

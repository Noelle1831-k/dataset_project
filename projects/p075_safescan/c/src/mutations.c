#include "app.h"

static int kind_bonus(const char *kind) {
  if (strcmp(kind, "SYS") == 0) {
    return 10;
  }
  if (strcmp(kind, "APP") == 0) {
    return 5;
  }
  return 0;
}

int threat_score(const Item *item) {
  long long acc = 0;
  for (size_t i = 0; item->hash[i] != '\0'; i += 1) {
    acc = (acc * 31 + (long long)(unsigned char)item->hash[i]) % 10000;
  }
  long long size_penalty = item->size / 1024;
  if (size_penalty > 30) {
    size_penalty = 30;
  }
  long long entropy = acc % 21;
  long long probe = acc % 7;
  long long total = item->severity + kind_bonus(item->kind);
  total += size_penalty + entropy + probe * 2;
  if (total > 100) {
    total = 100;
  }
  if (total < 0) {
    total = 0;
  }
  return (int)total;
}

int findings_for(const Item *item, int score) {
  int base = score / 20;
  if (item->size / 1024 >= 8) {
    base += 1;
  }
  return base + item->tampered;
}

void cmd_add(char tokens[][MAX_TOKEN], int count, Store *store) {
  if (count != 5) {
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
  char kind[MAX_KIND];
  normalize_kind(tokens[1], kind);
  if (kind[0] == '\0') {
    printf("ERR KIND\n");
    return;
  }
  long long size = 0;
  status = parse_bounded(tokens[2], 0, ITEM_SIZE_MAX, &size);
  if (status == PARSE_SYNTAX) {
    printf("ERR SYNTAX\n");
    return;
  }
  if (status == PARSE_RANGE) {
    printf("ERR RANGE\n");
    return;
  }
  char digest[MAX_HASH];
  if (!normalize_hash(tokens[3], digest)) {
    printf("ERR ARG\n");
    return;
  }
  long long severity = 0;
  status = parse_bounded(tokens[4], 0, 100, &severity);
  if (status == PARSE_SYNTAX) {
    printf("ERR SYNTAX\n");
    return;
  }
  if (status == PARSE_RANGE) {
    printf("ERR RANGE\n");
    return;
  }
  int id = (int)id_value;
  if (find_item(store, id) != NULL) {
    printf("ERR DUP_ID\n");
    return;
  }
  Item item;
  memset(&item, 0, sizeof(item));
  item.id = id;
  strncpy(item.kind, kind, MAX_KIND - 1);
  item.size = size;
  strncpy(item.hash, digest, MAX_HASH - 1);
  item.severity = (int)severity;
  strncpy(item.status, "NEW", sizeof(item.status) - 1);
  push_history(store, "ADD", NULL, id);
  put_item(store, &item);
  printf("OK ADD %d\n", id);
}

void cmd_scan(char tokens[][MAX_TOKEN], int count, Store *store) {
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
  push_history(store, "SCAN", item, item->id);
  int score = threat_score(item);
  item->score = score;
  strncpy(item->status, "SCANNED", sizeof(item->status) - 1);
  item->findings = findings_for(item, score);
  const char *verdict = "CLEAR";
  if (score >= store->threshold || item->tampered != 0) {
    item->alerts += 1;
    store->alerts += 1;
    verdict = "ALERT";
  }
  printf("SCAN %d SCORE %d FINDINGS %d %s\n", item->id, score, item->findings, verdict);
}

void cmd_integrity(char tokens[][MAX_TOKEN], int count, Store *store) {
  if (count != 2) {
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
  char digest[MAX_HASH];
  if (!normalize_hash(tokens[1], digest)) {
    printf("ERR ARG\n");
    return;
  }
  Item *item = find_item(store, (int)id_value);
  if (item == NULL) {
    printf("ERR NOT_FOUND\n");
    return;
  }
  push_history(store, "INTEGRITY", item, item->id);
  if (strcmp(digest, item->hash) == 0) {
    item->tampered = 0;
    printf("INTEGRITY %d MATCH\n", item->id);
    return;
  }
  item->tampered = 1;
  item->alerts += 1;
  store->alerts += 1;
  printf("INTEGRITY %d MISMATCH ALERT\n", item->id);
}

void cmd_del(char tokens[][MAX_TOKEN], int count, Store *store) {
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
  push_history(store, "DEL", item, item->id);
  remove_item(store, item->id);
  printf("OK DEL %d\n", (int)id_value);
}

void cmd_set(char tokens[][MAX_TOKEN], int count, Store *store) {
  if (count != 1) {
    printf("ERR SYNTAX\n");
    return;
  }
  long long value = 0;
  ParseStatus status = parse_bounded(tokens[0], 0, 100, &value);
  if (status == PARSE_SYNTAX) {
    printf("ERR SYNTAX\n");
    return;
  }
  if (status == PARSE_RANGE) {
    printf("ERR RANGE\n");
    return;
  }
  push_history(store, "SET", NULL, 0);
  store->threshold = (int)value;
  printf("OK SET %d\n", (int)value);
}

#include "app.h"

void parent_guard(Store *store, const char *bid, const char *parent, char *err, size_t cap) {
  err[0] = '\0';
  if (strcmp(parent, "-") == 0) {
    return;
  }
  if (!valid_id(parent)) {
    snprintf(err, cap, "ERR BAD_PARENT");
    return;
  }
  if (!store_has(store, parent)) {
    snprintf(err, cap, "ERR NOT_FOUND");
    return;
  }
  char cursor[32];
  strcpy(cursor, parent);
  int steps = 0;
  while (strcmp(cursor, "-") != 0 && steps < MAX_CHAIN) {
    if (strcmp(cursor, bid) == 0) {
      snprintf(err, cap, "ERR CYCLE");
      return;
    }
    Body *current = store_find(store, cursor);
    if (current == NULL) {
      break;
    }
    strcpy(cursor, current->parent);
    steps += 1;
  }
}

void cmd_add(Store *store, Reply *reply, char tokens[][64], int ntok) {
  if (ntok != 9) {
    reply_add(reply, "ERR SYNTAX");
    return;
  }
  const char *bid = tokens[1];
  const char *name = tokens[2];
  const char *kind = tokens[3];
  const char *parent = tokens[4];
  if (!valid_id(bid)) {
    reply_add(reply, "ERR BAD_ID");
    return;
  }
  if (!valid_name(name)) {
    reply_add(reply, "ERR BAD_NAME");
    return;
  }
  if (!valid_kind(kind)) {
    reply_add(reply, "ERR BAD_KIND");
    return;
  }
  if (strcmp(parent, "-") != 0 && !valid_id(parent)) {
    reply_add(reply, "ERR BAD_PARENT");
    return;
  }
  ll numbers[4];
  for (int i = 0; i < 4; i += 1) {
    if (!parse_int_strict(tokens[5 + i], &numbers[i])) {
      reply_add(reply, "ERR BAD_VALUE");
      return;
    }
  }
  if (numbers[0] < 1 || numbers[1] < 1 || numbers[2] < 0) {
    reply_add(reply, "ERR BAD_VALUE");
    return;
  }
  if (store_has(store, bid)) {
    reply_add(reply, "ERR DUP_ID");
    return;
  }
  char err[64];
  parent_guard(store, bid, parent, err, sizeof(err));
  if (err[0] != '\0') {
    reply_add(reply, err);
    return;
  }
  Body body;
  strcpy(body.bid, bid);
  strcpy(body.name, name);
  strcpy(body.kind, kind);
  strcpy(body.parent, parent);
  body.orbit = numbers[0];
  body.radius = numbers[1];
  body.distance = numbers[2];
  body.discovered = numbers[3];
  store_insert(store, &body);
  record_add(store, &body);
  char line[64];
  snprintf(line, sizeof(line), "OK ADD %s", bid);
  reply_add(reply, line);
}

void cmd_update(Store *store, Reply *reply, char tokens[][64], int ntok) {
  if (ntok != 4) {
    reply_add(reply, "ERR SYNTAX");
    return;
  }
  const char *bid = tokens[1];
  const char *field = tokens[2];
  const char *raw = tokens[3];
  if (!valid_id(bid)) {
    reply_add(reply, "ERR BAD_ID");
    return;
  }
  if (!valid_field(field)) {
    reply_add(reply, "ERR BAD_FIELD");
    return;
  }
  Body *body = store_find(store, bid);
  if (body == NULL) {
    reply_add(reply, "ERR NOT_FOUND");
    return;
  }
  char line[192];
  if (strcmp(field, "name") == 0) {
    if (!valid_name(raw)) {
      reply_add(reply, "ERR BAD_NAME");
      return;
    }
    char old[64];
    strcpy(old, body->name);
    body_set_text(body, field, raw);
    record_update(store, body, field, old, 0, 0);
    snprintf(line, sizeof(line), "OK UPDATE %s name %s", bid, raw);
    reply_add(reply, line);
    return;
  }
  if (strcmp(field, "kind") == 0) {
    if (!valid_kind(raw)) {
      reply_add(reply, "ERR BAD_KIND");
      return;
    }
    char old[16];
    strcpy(old, body->kind);
    body_set_text(body, field, raw);
    record_update(store, body, field, old, 0, 0);
    snprintf(line, sizeof(line), "OK UPDATE %s kind %s", bid, raw);
    reply_add(reply, line);
    return;
  }
  if (strcmp(field, "parent") == 0) {
    char old[32];
    strcpy(old, body->parent);
    char err[64];
    parent_guard(store, bid, raw, err, sizeof(err));
    if (err[0] != '\0') {
      reply_add(reply, err);
      return;
    }
    body_set_text(body, field, raw);
    record_update(store, body, field, old, 0, 0);
    snprintf(line, sizeof(line), "OK UPDATE %s parent %s", bid, raw);
    reply_add(reply, line);
    return;
  }
  ll value = 0;
  if (!parse_int_strict(raw, &value)) {
    reply_add(reply, "ERR BAD_VALUE");
    return;
  }
  if (strcmp(field, "orbit_days") == 0 && value < 1) {
    reply_add(reply, "ERR BAD_VALUE");
    return;
  }
  if (strcmp(field, "radius_km") == 0 && value < 1) {
    reply_add(reply, "ERR BAD_VALUE");
    return;
  }
  if (strcmp(field, "distance_km") == 0 && value < 0) {
    reply_add(reply, "ERR BAD_VALUE");
    return;
  }
  ll old = body_raw_field(body, field);
  body_set_num(body, field, value);
  record_update(store, body, field, "", old, 1);
  snprintf(line, sizeof(line), "OK UPDATE %s %s %lld", bid, field, value);
  reply_add(reply, line);
}

void cmd_del(Store *store, Reply *reply, char tokens[][64], int ntok) {
  if (ntok != 2) {
    reply_add(reply, "ERR SYNTAX");
    return;
  }
  const char *bid = tokens[1];
  if (!valid_id(bid)) {
    reply_add(reply, "ERR BAD_ID");
    return;
  }
  Body *body = store_find(store, bid);
  if (body == NULL) {
    reply_add(reply, "ERR NOT_FOUND");
    return;
  }
  if (store_has_children(store, bid)) {
    reply_add(reply, "ERR HAS_CHILDREN");
    return;
  }
  record_del(store, body);
  store_remove(store, bid);
  char line[64];
  snprintf(line, sizeof(line), "OK DEL %s", bid);
  reply_add(reply, line);
}

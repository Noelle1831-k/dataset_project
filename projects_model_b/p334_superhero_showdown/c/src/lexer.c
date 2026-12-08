#include "common.h"

static void lex_copy(char *dst, size_t cap, const char *src) {
  size_t len = strlen(src);
  if (len >= cap) {
    len = cap - 1;
  }
  memcpy(dst, src, len);
  dst[len] = '\0';
}

int lex_tokenize(const char *line, char tokens[][MAX_TOKEN_LEN], int max_tokens) {
  int count = 0;
  const char *cursor = line;
  while (*cursor != '\0') {
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
      cursor++;
    }
    if (*cursor == '\0') {
      break;
    }
    const char *start = cursor;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
      cursor++;
    }
    size_t len = (size_t)(cursor - start);
    if (count >= max_tokens) {
      return -1;
    }
    if (len >= MAX_TOKEN_LEN) {
      len = MAX_TOKEN_LEN - 1;
    }
    memcpy(tokens[count], start, len);
    tokens[count][len] = '\0';
    count++;
  }
  return count;
}

bool lex_valid_id(const char *text) {
  size_t len = strlen(text);
  if (len == 0 || len > ID_MAX_LEN) {
    return false;
  }
  for (size_t i = 0; i < len; i++) {
    const char ch = text[i];
    const bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
    const bool digit = ch >= '0' && ch <= '9';
    if (!letter && !digit && ch != '_' && ch != '-') {
      return false;
    }
  }
  return true;
}

static bool lex_parse_int(const char *text, int64_t *value) {
  size_t len = strlen(text);
  if (len == 0) {
    return false;
  }
  size_t start = text[0] == '-' ? 1 : 0;
  if (start >= len || len - start > INT_DIGITS_MAX) {
    return false;
  }
  for (size_t i = start; i < len; i++) {
    if (text[i] < '0' || text[i] > '9') {
      return false;
    }
  }
  *value = strtoll(text, NULL, 10);
  return true;
}

bool lex_decode_kv(char tokens[][MAX_TOKEN_LEN], int count, Fields *fields, const char **err) {
  fields->count = 0;
  for (int i = 0; i < count; i++) {
    char *eq = strchr(tokens[i], '=');
    if (eq == NULL || eq == tokens[i] || eq[1] == '\0') {
      *err = "SYNTAX";
      return false;
    }
    const size_t key_len = (size_t)(eq - tokens[i]);
    if (key_len > ID_MAX_LEN) {
      *err = "SYNTAX";
      return false;
    }
    char key[ID_MAX_LEN + 1];
    memcpy(key, tokens[i], key_len);
    key[key_len] = '\0';
    if (!lex_valid_id(key)) {
      *err = "SYNTAX";
      return false;
    }
    for (int j = 0; j < fields->count; j++) {
      if (strcmp(fields->items[j].key, key) == 0) {
        *err = "SYNTAX";
        return false;
      }
    }
    if (fields->count >= MAX_FIELDS) {
      *err = "SYNTAX";
      return false;
    }
    Field *slot = &fields->items[fields->count];
    lex_copy(slot->key, sizeof(slot->key), key);
    lex_copy(slot->value, sizeof(slot->value), eq + 1);
    fields->count++;
  }
  return true;
}

bool lex_require_field(const Fields *fields, const char *key, const char **value) {
  for (int i = 0; i < fields->count; i++) {
    if (strcmp(fields->items[i].key, key) == 0) {
      *value = fields->items[i].value;
      return true;
    }
  }
  return false;
}

bool lex_decode_range(const char *text, int64_t low, int64_t high, int64_t *value, const char **err) {
  int64_t parsed = 0;
  if (!lex_parse_int(text, &parsed)) {
    *err = "TYPE";
    return false;
  }
  if (parsed < low || parsed > high) {
    *err = "RANGE";
    return false;
  }
  *value = parsed;
  return true;
}

bool lex_reject_unknown(const Fields *fields, const char *const *allowed, int allowed_count) {
  for (int i = 0; i < fields->count; i++) {
    bool known = false;
    for (int j = 0; j < allowed_count; j++) {
      if (strcmp(fields->items[i].key, allowed[j]) == 0) {
        known = true;
        break;
      }
    }
    if (!known) {
      return false;
    }
  }
  return true;
}

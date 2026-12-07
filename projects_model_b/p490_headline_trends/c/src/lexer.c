#include "common.h"

void lex_trim(const char *raw, char *out, size_t cap) {
  size_t begin = 0;
  size_t end = strlen(raw);
  while (begin < end && isspace((unsigned char)raw[begin])) begin += 1;
  while (end > begin && isspace((unsigned char)raw[end - 1])) end -= 1;
  size_t span = end - begin;
  if (span >= cap) span = cap - 1;
  memcpy(out, raw + begin, span);
  out[span] = '\0';
}

void lex_lower(const char *src, char *dst, size_t cap) {
  size_t i = 0;
  while (src[i] != '\0' && i + 1 < cap) {
    dst[i] = (char)tolower((unsigned char)src[i]);
    i += 1;
  }
  dst[i] = '\0';
}

void lex_tokenize(const char *line, char *verb, size_t vcap, RawList *raw) {
  char token[192];
  size_t index = 0;
  size_t len = strlen(line);
  raw->n = 0;
  verb[0] = '\0';
  while (index < len) {
    while (index < len && (line[index] == ' ' || line[index] == '\t')) index += 1;
    if (index >= len) break;
    size_t start = index;
    while (index < len && line[index] != ' ' && line[index] != '\t') index += 1;
    size_t span = index - start;
    if (span >= sizeof(token)) span = sizeof(token) - 1;
    memcpy(token, line + start, span);
    token[span] = '\0';
    if (verb[0] == '\0') {
      size_t vi = 0;
      while (token[vi] != '\0' && vi + 1 < vcap) {
        verb[vi] = (char)toupper((unsigned char)token[vi]);
        vi += 1;
      }
      verb[vi] = '\0';
      continue;
    }
    if (raw->n >= MAX_FIELDS) return;
    RawField *field = &raw->items[raw->n];
    raw->n += 1;
    field->has_val = false;
    field->val[0] = '\0';
    char *eq = strchr(token, '=');
    if (eq == NULL) {
      snprintf(field->key, MAX_KEY, "%s", token);
    } else {
      size_t klen = (size_t)(eq - token);
      if (klen >= MAX_KEY) klen = MAX_KEY - 1;
      memcpy(field->key, token, klen);
      field->key[klen] = '\0';
      snprintf(field->val, MAX_VAL, "%s", eq + 1);
      field->has_val = true;
    }
    lex_lower(field->key, field->key, MAX_KEY);
  }
}

StatusCode lex_collect(const RawList *raw, FieldMap *out) {
  out->n = 0;
  for (int i = 0; i < raw->n; i += 1) {
    const RawField *field = &raw->items[i];
    if (field->key[0] == '\0' || !field->has_val) return ST_SYNTAX;
    for (int j = 0; j < out->n; j += 1) {
      if (strcmp(out->items[j].key, field->key) == 0) return ST_SYNTAX;
    }
    if (out->n >= MAX_FIELDS) return ST_SYNTAX;
    FieldItem *slot = &out->items[out->n];
    out->n += 1;
    snprintf(slot->key, MAX_KEY, "%s", field->key);
    snprintf(slot->val, MAX_VAL, "%s", field->val);
  }
  return ST_OK;
}

StatusCode lex_int(const char *raw, int64_t *value) {
  if (raw == NULL || raw[0] == '\0') return ST_BAD_ARG;
  size_t pos = 0;
  bool negative = false;
  if (raw[0] == '+' || raw[0] == '-') {
    negative = raw[0] == '-';
    pos = 1;
  }
  if (raw[pos] == '\0') return ST_BAD_ARG;
  int64_t acc = 0;
  while (raw[pos] != '\0') {
    char ch = raw[pos];
    if (ch < '0' || ch > '9') return ST_BAD_ARG;
    int64_t digit = (int64_t)(ch - '0');
    if (acc > (INT64_C(1000000000000000000) - digit) / 10) return ST_BAD_ARG;
    acc = acc * 10 + digit;
    pos += 1;
  }
  *value = negative ? -acc : acc;
  return ST_OK;
}

StatusCode lex_bounded(const char *raw, int64_t low, int64_t high, int64_t *value) {
  int64_t parsed = 0;
  StatusCode code = lex_int(raw, &parsed);
  if (code != ST_OK) return code;
  if (parsed < low || parsed > high) return ST_BAD_ARG;
  *value = parsed;
  return ST_OK;
}

StatusCode lex_category(const char *raw, char *out, size_t cap) {
  char lower[MAX_VAL];
  lex_lower(raw, lower, sizeof(lower));
  if (dom_is_category(lower)) {
    snprintf(out, cap, "%s", lower);
    return ST_OK;
  }
  return ST_BAD_ARG;
}

StatusCode lex_choice(const char *raw, const char *const *allowed, int count, char *out, size_t cap) {
  char lower[MAX_VAL];
  lex_lower(raw, lower, sizeof(lower));
  for (int i = 0; i < count; i += 1) {
    if (strcmp(allowed[i], lower) == 0) {
      snprintf(out, cap, "%s", lower);
      return ST_OK;
    }
  }
  return ST_BAD_ARG;
}

StatusCode lex_require(const FieldMap *fields, const char *const *keys, int count) {
  for (int i = 0; i < count; i += 1) {
    if (!fld_has(fields, keys[i])) return ST_SYNTAX;
  }
  return ST_OK;
}

const char *fld_get(const FieldMap *map, const char *key) {
  for (int i = 0; i < map->n; i += 1) {
    if (strcmp(map->items[i].key, key) == 0) return map->items[i].val;
  }
  return NULL;
}

bool fld_has(const FieldMap *map, const char *key) {
  return fld_get(map, key) != NULL;
}

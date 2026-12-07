#include "common.h"

static void copy_lower(char *out, const char *text, size_t capacity) {
  size_t i = 0;
  for (; text[i] != '\0' && i + 1 < capacity; ++i) {
    out[i] = (char)tolower((unsigned char)text[i]);
  }
  out[i] = '\0';
}

static void copy_upper(char *out, const char *text, size_t capacity) {
  size_t i = 0;
  for (; text[i] != '\0' && i + 1 < capacity; ++i) {
    out[i] = (char)toupper((unsigned char)text[i]);
  }
  out[i] = '\0';
}

static bool parse_i64(const char *text, int64_t *value) {
  const char *p = text;
  bool negative = false;
  if (*p == '+' || *p == '-') {
    negative = *p == '-';
    ++p;
  }
  if (*p == '\0') return false;
  uint64_t acc = 0;
  for (; *p != '\0'; ++p) {
    if (*p < '0' || *p > '9') return false;
    unsigned digit = (unsigned)(*p - '0');
    if (acc > ((uint64_t)INT64_MAX - digit) / 10U) return false;
    acc = acc * 10U + digit;
  }
  *value = negative ? -(int64_t)acc : (int64_t)acc;
  return true;
}

static bool key_allowed(const char *key, const char *required[], int rcount,
                        const char *optional[], int ocount) {
  for (int i = 0; i < rcount; ++i) {
    if (strcmp(key, required[i]) == 0) return true;
  }
  for (int i = 0; i < ocount; ++i) {
    if (strcmp(key, optional[i]) == 0) return true;
  }
  return false;
}

static int find_key(const FieldMap *fields, const char *key) {
  for (int i = 0; i < fields->count; ++i) {
    if (strcmp(fields->keys[i], key) == 0) return i;
  }
  return -1;
}

StatusCode lex_decode(const char *line, char command[KEY_LEN], FieldMap *fields) {
  char working[600];
  snprintf(working, sizeof(working), "%s", line);
  char *save = NULL;
  char *token = strtok_r(working, " \t\r\n", &save);
  if (token == NULL) return ST_OK;
  copy_upper(command, token, KEY_LEN);
  const char *required[4];
  int rcount = 0;
  const char *optional[8];
  int ocount = 0;
  if (strcmp(command, "INIT") == 0) {
    required[rcount++] = "regions";
    required[rcount++] = "gold";
    required[rcount++] = "troops";
    optional[ocount++] = "capacity";
  } else if (strcmp(command, "MARCH") == 0) {
    required[rcount++] = "region";
    required[rcount++] = "troops";
  } else if (strcmp(command, "RECRUIT") == 0) {
    required[rcount++] = "troops";
  } else if (strcmp(command, "ROLLBACK") == 0) {
    required[rcount++] = "steps";
  } else if (strcmp(command, "FILTER") == 0) {
    optional[ocount++] = "terrain";
    optional[ocount++] = "owner";
    optional[ocount++] = "min_value";
    optional[ocount++] = "max_defense";
    optional[ocount++] = "sort";
    optional[ocount++] = "order";
    optional[ocount++] = "top";
  } else if (strcmp(command, "REPORT") != 0) {
    return ST_CMD;
  }
  fields->count = 0;
  while ((token = strtok_r(NULL, " \t\r\n", &save)) != NULL) {
    char *eq = strchr(token, '=');
    if (eq == NULL || eq == token || eq[1] == '\0' || strchr(eq + 1, '=') != NULL)
      return ST_SYNTAX;
    if (fields->count >= FIELD_MAX) return ST_KEY;
    *eq = '\0';
    copy_lower(fields->keys[fields->count], token, KEY_LEN);
    snprintf(fields->values[fields->count], VAL_LEN, "%s", eq + 1);
    if (!key_allowed(fields->keys[fields->count], required, rcount, optional, ocount))
      return ST_KEY;
    if (find_key(fields, fields->keys[fields->count]) >= 0) return ST_DUP;
    fields->count += 1;
  }
  for (int i = 0; i < rcount; ++i) {
    if (find_key(fields, required[i]) < 0) return ST_MISSING;
  }
  return ST_OK;
}

const char *lex_get(const FieldMap *fields, const char *key) {
  int index = find_key(fields, key);
  return index < 0 ? NULL : fields->values[index];
}

StatusCode lex_int(const FieldMap *fields, const char *key, int64_t fallback,
                   int64_t low, int64_t high, int64_t *value) {
  const char *raw = lex_get(fields, key);
  if (raw == NULL) {
    *value = fallback;
    return ST_OK;
  }
  int64_t parsed = 0;
  if (!parse_i64(raw, &parsed)) return ST_TYPE;
  if (parsed < low || parsed > high) return ST_RANGE;
  *value = parsed;
  return ST_OK;
}

StatusCode lex_enum(const FieldMap *fields, const char *key, const char *fallback,
                    const char **allowed, int count, char value[16]) {
  const char *raw = lex_get(fields, key);
  copy_lower(value, raw == NULL ? fallback : raw, 16);
  for (int i = 0; i < count; ++i) {
    if (strcmp(value, allowed[i]) == 0) return ST_OK;
  }
  return ST_VALUE;
}

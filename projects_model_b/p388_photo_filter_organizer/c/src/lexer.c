#include "common.h"

/* Field-map probes shared by every command module. */

bool fld_has(const Fields *fields, const char *key) {
  int i;
  for (i = 0; i < fields->count; i++) {
    if (strcmp(fields->keys[i], key) == 0) {
      return true;
    }
  }
  return false;
}

const char *fld_get(const Fields *fields, const char *key, const char *fallback) {
  int i;
  for (i = 0; i < fields->count; i++) {
    if (strcmp(fields->keys[i], key) == 0) {
      return fields->values[i];
    }
  }
  return fallback;
}

StatusCode lex_split(const char *raw, char words[][WORD_LEN], int *count, Err *err) {
  /* Split a raw line on ASCII whitespace into bounded word slots. */
  int total = 0;
  size_t pos = 0;
  size_t length = strlen(raw);
  while (pos < length) {
    size_t start = pos;
    size_t span;
    while (pos < length && (raw[pos] == ' ' || raw[pos] == '\t' ||
                            raw[pos] == '\r' || raw[pos] == '\n')) {
      pos++;
    }
    start = pos;
    while (pos < length && !(raw[pos] == ' ' || raw[pos] == '\t' ||
                             raw[pos] == '\r' || raw[pos] == '\n')) {
      pos++;
    }
    span = pos - start;
    if (span == 0) {
      continue;
    }
    if (total >= MAX_WORDS || span >= WORD_LEN) {
      *err = "BAD_SYNTAX";
      return ST_BAD_ARG;
    }
    memcpy(words[total], raw + start, span);
    words[total][span] = '\0';
    total++;
  }
  *count = total;
  return ST_OK;
}

StatusCode lex_parse(const char *raw, char *verb, size_t verb_len, Fields *fields,
                     Err *err) {
  /* Decode one command line into an uppercase verb plus raw field pairs. */
  char words[MAX_WORDS][WORD_LEN];
  int count = 0;
  int i;
  size_t k;
  if (lex_split(raw, words, &count, err) != ST_OK) {
    return ST_BAD_ARG;
  }
  if (count == 0) {
    *err = "BAD_SYNTAX";
    return ST_BAD_ARG;
  }
  if (strlen(words[0]) >= verb_len) {
    *err = "BAD_SYNTAX";
    return ST_BAD_ARG;
  }
  snprintf(verb, verb_len, "%s", words[0]);
  for (k = 0; verb[k] != '\0'; k++) {
    verb[k] = (char)toupper((unsigned char)verb[k]);
    if (!isalpha((unsigned char)verb[k])) {
      *err = "BAD_SYNTAX";
      return ST_BAD_ARG;
    }
  }
  fields->count = 0;
  for (i = 1; i < count; i++) {
    char *eq = strchr(words[i], '=');
    size_t key_len;
    if (eq == NULL || eq == words[i] || *(eq + 1) == '\0') {
      *err = "BAD_SYNTAX";
      return ST_BAD_ARG;
    }
    if (fields->count >= MAX_FIELDS) {
      *err = "BAD_SYNTAX";
      return ST_BAD_ARG;
    }
    key_len = (size_t)(eq - words[i]);
    if (key_len >= FIELD_KEY_LEN) {
      *err = "BAD_SYNTAX";
      return ST_BAD_ARG;
    }
    snprintf(fields->keys[fields->count], FIELD_KEY_LEN, "%.*s", (int)key_len,
             words[i]);
    for (k = 0; fields->keys[fields->count][k] != '\0'; k++) {
      fields->keys[fields->count][k] =
          (char)tolower((unsigned char)fields->keys[fields->count][k]);
    }
    if (fld_has(fields, fields->keys[fields->count])) {
      *err = "BAD_SYNTAX";
      return ST_BAD_ARG;
    }
    if (strlen(eq + 1) >= FIELD_VAL_LEN) {
      *err = "BAD_SYNTAX";
      return ST_BAD_ARG;
    }
    snprintf(fields->values[fields->count], FIELD_VAL_LEN, "%s", eq + 1);
    fields->count++;
  }
  return ST_OK;
}

StatusCode lex_int(const char *raw, int64_t lo, int64_t hi, int64_t *out, Err *err) {
  /* Strictly decimal integer decode bounded by [lo, hi]. */
  size_t pos = 0;
  size_t length = strlen(raw);
  int64_t sign = 1;
  int64_t value = 0;
  if (length == 0) {
    *err = "BAD_SYNTAX";
    return ST_BAD_ARG;
  }
  if (raw[0] == '+' || raw[0] == '-') {
    if (raw[0] == '-') {
      sign = -1;
    }
    pos = 1;
  }
  if (pos == length) {
    *err = "BAD_SYNTAX";
    return ST_BAD_ARG;
  }
  for (; pos < length; pos++) {
    if (!isdigit((unsigned char)raw[pos])) {
      *err = "BAD_SYNTAX";
      return ST_BAD_ARG;
    }
    value = value * 10 + (raw[pos] - '0');
    if (value > 1000000000000LL) {
      *err = "BAD_SYNTAX";
      return ST_BAD_ARG;
    }
  }
  value *= sign;
  if (value < lo || value > hi) {
    *err = "BAD_RANGE";
    return ST_BAD_ARG;
  }
  *out = value;
  return ST_OK;
}

StatusCode lex_text(const char *raw, bool allow_dash, char *out, size_t out_len,
                    Err *err) {
  /* Validate a printable ASCII token, mapping "-" to empty when allowed. */
  size_t k;
  if (strlen(raw) >= out_len) {
    *err = "BAD_SYNTAX";
    return ST_BAD_ARG;
  }
  for (k = 0; raw[k] != '\0'; k++) {
    int code = (int)(unsigned char)raw[k];
    if (code < 33 || code > 126) {
      *err = "BAD_SYNTAX";
      return ST_BAD_ARG;
    }
  }
  if (strcmp(raw, "-") == 0) {
    if (!allow_dash) {
      *err = "EMPTY_FIELD";
      return ST_BAD_ARG;
    }
    out[0] = '\0';
    return ST_OK;
  }
  snprintf(out, out_len, "%s", raw);
  return ST_OK;
}

StatusCode lex_style(const char *raw, char *out, size_t out_len, Err *err) {
  /* Normalize and validate a style token against the fixed enum list. */
  char token[STYLE_LEN];
  size_t k;
  size_t length = strlen(raw);
  if (length == 0 || length >= STYLE_LEN) {
    *err = "BAD_STYLE";
    return ST_BAD_ARG;
  }
  for (k = 0; k <= length; k++) {
    token[k] = (char)toupper((unsigned char)raw[k]);
  }
  for (k = 0; k < (size_t)STYLE_COUNT; k++) {
    if (strcmp(token, STYLE_NAMES[k]) == 0) {
      snprintf(out, out_len, "%s", token);
      return ST_OK;
    }
  }
  *err = "BAD_STYLE";
  return ST_BAD_ARG;
}

StatusCode lex_tags(const char *raw, char tags[][TAG_LEN], int *count, Err *err) {
  /* Decode a comma separated tag list into lowercase unique tokens. */
  int total = 0;
  size_t pos = 0;
  size_t length = strlen(raw);
  *count = 0;
  if (strcmp(raw, "-") == 0) {
    return ST_OK;
  }
  if (length > 0 && raw[length - 1] == ',') {
    *err = "BAD_TAGS";
    return ST_BAD_ARG;
  }
  while (pos <= length) {
    size_t start = pos;
    size_t span;
    size_t k;
    while (pos < length && raw[pos] != ',') {
      pos++;
    }
    span = pos - start;
    if (span == 0 || span >= TAG_LEN || total >= MAX_TAGS) {
      *err = "BAD_TAGS";
      return ST_BAD_ARG;
    }
    for (k = 0; k < span; k++) {
      unsigned char ch = (unsigned char)raw[start + k];
      if (!isalnum(ch)) {
        *err = "BAD_TAGS";
        return ST_BAD_ARG;
      }
      tags[total][k] = (char)tolower(ch);
    }
    tags[total][span] = '\0';
    {
      int seen = 0;
      int t;
      for (t = 0; t < total; t++) {
        if (strcmp(tags[t], tags[total]) == 0) {
          seen = 1;
          break;
        }
      }
      if (!seen) {
        total++;
      }
    }
    pos++;
  }
  *count = total;
  return ST_OK;
}

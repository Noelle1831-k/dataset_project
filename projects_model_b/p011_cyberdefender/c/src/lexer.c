#include "common.h"

static bool is_ident_char(char ch) {
  return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
         (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
}

static bool is_digit_char(char ch) {
  return ch >= '0' && ch <= '9';
}

int lex_tokenize(const char *line, char tokens[][MAX_TOKEN_LEN]) {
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
    size_t length = 0;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
      cursor++;
      length++;
    }
    if (count >= MAX_TOKENS || length >= MAX_TOKEN_LEN) {
      return -1;
    }
    memcpy(tokens[count], start, length);
    tokens[count][length] = '\0';
    count++;
  }
  return count;
}

StatusCode lex_parse_uint(const char *token, int64_t low, int64_t high, int64_t *out) {
  if (token == NULL) {
    return ST_BAD_ARG;
  }
  size_t length = strlen(token);
  if (length == 0 || length > 12) {
    return ST_BAD_ARG;
  }
  int64_t value = 0;
  for (size_t index = 0; index < length; index++) {
    if (!is_digit_char(token[index])) {
      return ST_BAD_ARG;
    }
    value = value * 10 + (int64_t)(token[index] - '0');
  }
  if (value < low || value > high) {
    return ST_BAD_ARG;
  }
  *out = value;
  return ST_OK;
}

static StatusCode parse_ident(const char *token, size_t max_length, char *out) {
  if (token == NULL) {
    return ST_BAD_ARG;
  }
  size_t length = strlen(token);
  if (length == 0 || length > max_length) {
    return ST_BAD_ARG;
  }
  for (size_t index = 0; index < length; index++) {
    if (!is_ident_char(token[index])) {
      return ST_BAD_ARG;
    }
  }
  memcpy(out, token, length + 1);
  return ST_OK;
}

StatusCode lex_parse_id(const char *token, char *out) {
  return parse_ident(token, 15, out);
}

StatusCode lex_parse_source(const char *token, char *out) {
  return parse_ident(token, 31, out);
}

StatusCode lex_parse_pairs(char tokens[][MAX_TOKEN_LEN], int start, int end,
                           const char *allowed[], int allowed_count, PairList *out) {
  out->count = 0;
  for (int index = start; index < end; index++) {
    const char *token = tokens[index];
    const char *equals = strchr(token, '=');
    if (equals == NULL || equals == token) {
      return ST_SYNTAX;
    }
    if (strchr(equals + 1, '=') != NULL) {
      return ST_SYNTAX;
    }
    const char *value = equals + 1;
    if (*value == '\0') {
      return ST_SYNTAX;
    }
    char key[24];
    size_t key_length = (size_t)(equals - token);
    if (key_length >= sizeof key) {
      return ST_SYNTAX;
    }
    memcpy(key, token, key_length);
    key[key_length] = '\0';
    bool allowed_key = false;
    for (int scan = 0; scan < allowed_count; scan++) {
      if (strcmp(key, allowed[scan]) == 0) {
        allowed_key = true;
      }
    }
    if (!allowed_key) {
      return ST_SYNTAX;
    }
    for (int scan = 0; scan < out->count; scan++) {
      if (strcmp(out->items[scan].key, key) == 0) {
        return ST_DUPLICATE;
      }
    }
    if (out->count >= MAX_PAIRS) {
      return ST_SYNTAX;
    }
    snprintf(out->items[out->count].key, sizeof out->items[out->count].key, "%s", key);
    snprintf(out->items[out->count].value, sizeof out->items[out->count].value, "%s", value);
    out->count++;
  }
  return ST_OK;
}

const char *lex_find(const PairList *pairs, const char *key) {
  for (int index = 0; index < pairs->count; index++) {
    if (strcmp(pairs->items[index].key, key) == 0) {
      return pairs->items[index].value;
    }
  }
  return NULL;
}

StatusCode lex_require(const PairList *pairs, const char *names[], int count) {
  for (int index = 0; index < count; index++) {
    if (lex_find(pairs, names[index]) == NULL) {
      return ST_BAD_ARG;
    }
  }
  return ST_OK;
}

#include "common.h"

static bool lex_is_id_char(char ch) {
  return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
         (ch >= '0' && ch <= '9') || ch == '_';
}

static bool lex_allowed(const char *key, const char *const *allowed, int n) {
  int index = 0;
  for (index = 0; index < n; index++) {
    if (strcmp(key, allowed[index]) == 0) {
      return true;
    }
  }
  return false;
}

StatusCode lex_split(const char *line, TokenList *out) {
  size_t length = strlen(line);
  size_t start = 0;
  size_t span = 0;
  char *cursor = NULL;
  while (length > 0 && isspace((unsigned char)line[length - 1])) {
    length--;
  }
  while (start < length && isspace((unsigned char)line[start])) {
    start++;
  }
  span = length - start;
  if (span >= LEX_MAX_LINE) {
    return ST_SYNTAX;
  }
  memcpy(out->storage, line + start, span);
  out->storage[span] = '\0';
  out->count = 0;
  cursor = out->storage;
  while (*cursor != '\0') {
    while (*cursor == ' ') {
      cursor++;
    }
    if (*cursor == '\0') {
      break;
    }
    if (out->count >= LEX_MAX_TOKENS) {
      return ST_SYNTAX;
    }
    out->items[out->count++] = cursor;
    while (*cursor != '\0' && *cursor != ' ') {
      cursor++;
    }
    if (*cursor == ' ') {
      *cursor = '\0';
      cursor++;
    }
  }
  return ST_OK;
}

StatusCode lex_pairs(TokenList *tokens, PairList *out,
                     const char *const *allowed, int nallowed) {
  int index = 0;
  int seen = 0;
  out->count = 0;
  for (index = 0; index < tokens->count; index++) {
    char *token = tokens->items[index];
    char *eq = strchr(token, '=');
    if (eq == NULL || eq == token || eq[1] == '\0' || strchr(eq + 1, '=') != NULL) {
      return ST_SYNTAX;
    }
    *eq = '\0';
    if (!lex_allowed(token, allowed, nallowed)) {
      return ST_SYNTAX;
    }
    for (seen = 0; seen < out->count; seen++) {
      if (strcmp(out->keys[seen], token) == 0) {
        return ST_SYNTAX;
      }
    }
    if (out->count >= LEX_MAX_TOKENS) {
      return ST_SYNTAX;
    }
    out->keys[out->count] = token;
    out->values[out->count] = eq + 1;
    out->count++;
  }
  return ST_OK;
}

StatusCode lex_exact(const PairList *pairs, const char *const *allowed,
                     int nallowed) {
  int index = 0;
  if (pairs->count != nallowed) {
    return ST_SYNTAX;
  }
  for (index = 0; index < nallowed; index++) {
    if (lex_get(pairs, allowed[index]) == NULL) {
      return ST_SYNTAX;
    }
  }
  return ST_OK;
}

const char *lex_get(const PairList *pairs, const char *key) {
  int index = 0;
  for (index = 0; index < pairs->count; index++) {
    if (strcmp(pairs->keys[index], key) == 0) {
      return pairs->values[index];
    }
  }
  return NULL;
}

StatusCode lex_int(const char *raw, int64_t low, int64_t high, int64_t *out) {
  int64_t value = 0;
  const char *cursor = raw;
  if (raw == NULL || *raw == '\0') {
    return ST_BAD_ARG;
  }
  for (cursor = raw; *cursor != '\0'; cursor++) {
    if (*cursor < '0' || *cursor > '9') {
      return ST_BAD_ARG;
    }
    value = value * 10 + (int64_t)(*cursor - '0');
    if (value > high) {
      return ST_BAD_ARG;
    }
  }
  if (value < low) {
    return ST_BAD_ARG;
  }
  *out = value;
  return ST_OK;
}

StatusCode lex_id(const char *raw, char *out, size_t cap) {
  size_t index = 0;
  size_t length = 0;
  if (raw == NULL) {
    return ST_BAD_ARG;
  }
  length = strlen(raw);
  if (length == 0 || length >= cap || length > 24) {
    return ST_BAD_ARG;
  }
  for (index = 0; index < length; index++) {
    if (!lex_is_id_char(raw[index])) {
      return ST_BAD_ARG;
    }
  }
  memcpy(out, raw, length + 1);
  return ST_OK;
}

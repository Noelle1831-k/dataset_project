#include "common.h"

void lb_clear(LineBuf *out) {
  int index;
  for (index = 0; index < out->count; index += 1) {
    free(out->items[index]);
    out->items[index] = NULL;
  }
  out->count = 0;
}

void lb_push(LineBuf *out, const char *text) {
  size_t size;
  char *copy;
  if (out->count >= SM_LINE_BUF) {
    return;
  }
  size = strlen(text) + 1;
  copy = (char *)malloc(size);
  if (copy == NULL) {
    return;
  }
  memcpy(copy, text, size);
  out->items[out->count] = copy;
  out->count += 1;
}

const char *lex_error_code(StatusCode status) {
  switch (status) {
    case ST_BAD_SYNTAX:
      return "BAD_SYNTAX";
    case ST_BAD_ARG:
      return "BAD_ARG";
    case ST_BAD_TYPE:
      return "BAD_TYPE";
    case ST_RANGE:
      return "RANGE";
    case ST_DUPLICATE:
      return "DUPLICATE";
    case ST_NOT_FOUND:
      return "NOT_FOUND";
    case ST_EMPTY:
      return "EMPTY";
    case ST_STATE:
      return "STATE";
    default:
      return "OK";
  }
}

StatusCode lex_decode(const char *line, char *command, Pair *pairs, int *pair_count) {
  char work[SM_LINE_MAX + 1];
  char *cursor;
  size_t length = strlen(line);
  int count = 0;
  if (length > SM_LINE_MAX) {
    return ST_BAD_SYNTAX;
  }
  memcpy(work, line, length + 1);
  cursor = work;
  while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
    cursor += 1;
  }
  if (*cursor == '\0') {
    return ST_BAD_SYNTAX;
  }
  {
    char *start = cursor;
    size_t index;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
      cursor += 1;
    }
    if (*cursor != '\0') {
      *cursor = '\0';
      cursor += 1;
    }
    if (strlen(start) >= 32) {
      return ST_BAD_SYNTAX;
    }
    for (index = 0; start[index] != '\0'; index += 1) {
      command[index] = (char)toupper((unsigned char)start[index]);
    }
    command[index] = '\0';
  }
  while (*cursor != '\0') {
    char *token;
    char *split;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
      cursor += 1;
    }
    if (*cursor == '\0') {
      break;
    }
    token = cursor;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
      cursor += 1;
    }
    if (*cursor != '\0') {
      *cursor = '\0';
      cursor += 1;
    }
    split = strchr(token, '=');
    if (split == NULL || split == token || split[1] == '\0') {
      return ST_BAD_SYNTAX;
    }
    *split = '\0';
    if (strlen(token) > SM_KEY_MAX || strlen(split + 1) > SM_VAL_MAX) {
      return ST_BAD_SYNTAX;
    }
    for (char *ch = token; *ch != '\0'; ch += 1) {
      *ch = (char)tolower((unsigned char)*ch);
    }
    for (int existing = 0; existing < count; existing += 1) {
      if (strcmp(pairs[existing].key, token) == 0) {
        return ST_BAD_ARG;
      }
    }
    if (count >= SM_MAX_PAIRS) {
      return ST_BAD_ARG;
    }
    memcpy(pairs[count].key, token, strlen(token) + 1);
    memcpy(pairs[count].value, split + 1, strlen(split + 1) + 1);
    count += 1;
  }
  *pair_count = count;
  return ST_OK;
}

StatusCode lex_parse_int(const char *raw, int64_t *value) {
  size_t length = strlen(raw);
  size_t index;
  if (length == 0) {
    return ST_BAD_TYPE;
  }
  for (index = 0; index < length; index += 1) {
    if (raw[index] < '0' || raw[index] > '9') {
      return ST_BAD_TYPE;
    }
  }
  if (length > 9) {
    return ST_RANGE;
  }
  *value = (int64_t)strtoll(raw, NULL, 10);
  return ST_OK;
}

StatusCode lex_parse_id(const char *raw, char *out) {
  size_t length = strlen(raw);
  size_t index;
  if (length == 0 || length > SM_ID_MAX) {
    return ST_BAD_ARG;
  }
  for (index = 0; index < length; index += 1) {
    char ch = raw[index];
    bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
    bool digit = ch >= '0' && ch <= '9';
    if (!letter && !digit && ch != '_' && ch != '-') {
      return ST_BAD_ARG;
    }
  }
  memcpy(out, raw, length + 1);
  return ST_OK;
}

StatusCode lex_require(const Pair *pairs, int pair_count, const char *const *keys,
                       int key_count, const char **values) {
  int index;
  if (pair_count != key_count) {
    return ST_BAD_ARG;
  }
  for (index = 0; index < key_count; index += 1) {
    int slot;
    bool found = false;
    for (slot = 0; slot < pair_count; slot += 1) {
      if (strcmp(pairs[slot].key, keys[index]) == 0) {
        values[index] = pairs[slot].value;
        found = true;
        break;
      }
    }
    if (!found) {
      return ST_BAD_ARG;
    }
  }
  return ST_OK;
}

StatusCode lex_bounded(int64_t value, int64_t low, int64_t high, int64_t *out) {
  if (value < low || value > high) {
    return ST_RANGE;
  }
  *out = value;
  return ST_OK;
}

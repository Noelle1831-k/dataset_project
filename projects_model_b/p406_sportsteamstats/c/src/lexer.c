#include "common.h"

const char *lex_status_name(StatusCode code) {
  switch (code) {
    case ST_OK: return "OK";
    case ST_SYNTAX: return "SYNTAX";
    case ST_BAD_TYPE: return "BAD_TYPE";
    case ST_BAD_ARG: return "ARG";
    case ST_RANGE: return "RANGE";
    case ST_DUP: return "DUP";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_CONFLICT: return "CONFLICT";
    case ST_EMPTY: return "EMPTY";
    case ST_UNKNOWN: return "UNKNOWN_CMD";
    default: return "INTERNAL";
  }
}

static bool lex_space(char ch) {
  return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
         ch == '\f' || ch == '\v';
}

StatusCode lex_split(const char *raw, ParsedLine *line) {
  size_t token_count = 0;
  char tokens[MAX_PAIRS + 1][VALUE_SIZE];
  const char *cursor = raw;
  line->empty = true;
  line->count = 0;
  while (*cursor != '\0') {
    while (*cursor != '\0' && lex_space(*cursor)) cursor += 1;
    if (*cursor == '\0') break;
    if (token_count >= MAX_PAIRS + 1) return ST_SYNTAX;
    size_t length = 0;
    while (*cursor != '\0' && !lex_space(*cursor)) {
      if (length + 1 >= VALUE_SIZE) return ST_SYNTAX;
      tokens[token_count][length++] = *cursor++;
    }
    tokens[token_count][length] = '\0';
    token_count += 1;
  }
  if (token_count == 0) return ST_OK;
  line->empty = false;
  if (strlen(tokens[0]) >= COMMAND_SIZE) return ST_SYNTAX;
  for (size_t index = 0; tokens[0][index] != '\0'; index += 1) {
    line->command[index] = (char)toupper((unsigned char)tokens[0][index]);
  }
  line->command[strlen(tokens[0])] = '\0';
  if (strcmp(line->command, "EXIT") == 0 || strcmp(line->command, "QUIT") == 0) {
    line->count = token_count - 1;
    return ST_OK;
  }
  for (size_t index = 1; index < token_count; index += 1) {
    char *equals = strchr(tokens[index], '=');
    if (equals == NULL) return ST_SYNTAX;
    *equals = '\0';
    const char *key = tokens[index];
    const char *value = equals + 1;
    if (*key == '\0' || *value == '\0') return ST_SYNTAX;
    if (strlen(key) >= KEY_SIZE || strlen(value) >= VALUE_SIZE) return ST_SYNTAX;
    if (line->count >= MAX_PAIRS) return ST_SYNTAX;
    for (size_t pos = 0; key[pos] != '\0'; pos += 1) {
      line->keys[line->count][pos] = (char)tolower((unsigned char)key[pos]);
    }
    line->keys[line->count][strlen(key)] = '\0';
    memcpy(line->values[line->count], value, strlen(value) + 1);
    for (size_t prior = 0; prior < line->count; prior += 1) {
      if (strcmp(line->keys[prior], line->keys[line->count]) == 0) return ST_SYNTAX;
    }
    line->count += 1;
  }
  return ST_OK;
}

StatusCode lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out) {
  size_t index = 0;
  bool negative = false;
  int64_t value = 0;
  if (text == NULL || text[0] == '\0') return ST_BAD_TYPE;
  if (text[0] == '-') {
    negative = true;
    index = 1;
  }
  if (text[index] == '\0') return ST_BAD_TYPE;
  for (; text[index] != '\0'; index += 1) {
    if (text[index] < '0' || text[index] > '9') return ST_BAD_TYPE;
    int64_t digit = text[index] - '0';
    if (value > (INT64_MAX - digit) / 10) return ST_RANGE;
    value = value * 10 + digit;
  }
  if (negative) value = -value;
  if (value < low || value > high) return ST_RANGE;
  *out = value;
  return ST_OK;
}

const char *lex_get(const ParsedLine *line, const char *key) {
  for (size_t index = 0; index < line->count; index += 1) {
    if (strcmp(line->keys[index], key) == 0) return line->values[index];
  }
  return NULL;
}

static bool lex_in_list(const char *key, const char *const *items, size_t count) {
  for (size_t index = 0; index < count; index += 1) {
    if (strcmp(key, items[index]) == 0) return true;
  }
  return false;
}

StatusCode lex_validate(const ParsedLine *line, const char *const *required,
                        size_t required_count, const char *const *optional,
                        size_t optional_count) {
  for (size_t index = 0; index < required_count; index += 1) {
    if (lex_get(line, required[index]) == NULL) return ST_BAD_ARG;
  }
  for (size_t index = 0; index < line->count; index += 1) {
    if (!lex_in_list(line->keys[index], required, required_count) &&
        !lex_in_list(line->keys[index], optional, optional_count)) {
      return ST_BAD_ARG;
    }
  }
  return ST_OK;
}

bool lex_valid_id(const char *value) {
  size_t length = strlen(value);
  if (length < 1 || length > 16) return false;
  for (size_t index = 0; value[index] != '\0'; index += 1) {
    char ch = value[index];
    if (!(isalnum((unsigned char)ch) || ch == '_' || ch == '-')) return false;
  }
  return true;
}

bool lex_valid_name(const char *value) {
  size_t length = strlen(value);
  if (length < 1 || length > 24) return false;
  for (size_t index = 0; value[index] != '\0'; index += 1) {
    char ch = value[index];
    if (!(isalnum((unsigned char)ch) || ch == '_' || ch == '-' || ch == '.')) {
      return false;
    }
  }
  return true;
}

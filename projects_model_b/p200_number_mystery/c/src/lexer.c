#include "common.h"

static bool lex_alpha(const char *text)
{
  if (*text == '\0') {
    return false;
  }
  while (*text != '\0') {
    if (!isalpha((unsigned char)*text)) {
      return false;
    }
    text++;
  }
  return true;
}

static void lex_lower(char *text)
{
  while (*text != '\0') {
    *text = (char)tolower((unsigned char)*text);
    text++;
  }
}

static StatusCode lex_copy_token(char *destination, size_t size, const char *source)
{
  size_t length = strlen(source);
  if (length >= size) {
    return ST_SYNTAX;
  }
  memcpy(destination, source, length + 1);
  return ST_OK;
}

StatusCode lex_parse_line(const char *text, bool *blank, ParsedLine *out)
{
  char work[MAX_LINE + 1];
  char *tokens[MAX_TOKENS + 1];
  int token_count = 0;
  size_t length = strlen(text);

  *blank = false;
  if (length > MAX_LINE) {
    return ST_SYNTAX;
  }
  memcpy(work, text, length + 1);
  char *cursor = work;
  while (*cursor != '\0') {
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
      cursor++;
    }
    if (*cursor == '\0') {
      break;
    }
    if (token_count >= MAX_TOKENS) {
      return ST_SYNTAX;
    }
    tokens[token_count++] = cursor;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
      cursor++;
    }
    if (*cursor != '\0') {
      *cursor = '\0';
      cursor++;
    }
  }
  if (token_count == 0) {
    *blank = true;
    return ST_OK;
  }
  if (!lex_alpha(tokens[0]) || strchr(tokens[0], '=') != NULL) {
    return ST_SYNTAX;
  }
  memset(out, 0, sizeof(*out));
  StatusCode status = lex_copy_token(out->command, sizeof(out->command), tokens[0]);
  if (status != ST_OK) {
    return status;
  }
  lex_lower(out->command);
  for (int i = 1; i < token_count; i++) {
    char *equal = strchr(tokens[i], '=');
    if (equal == NULL || strchr(equal + 1, '=') != NULL || equal == tokens[i]
        || *(equal + 1) == '\0') {
      return ST_SYNTAX;
    }
    *equal = '\0';
    if (!lex_alpha(tokens[i])) {
      return ST_SYNTAX;
    }
    lex_lower(tokens[i]);
    for (int j = 0; j < out->count; j++) {
      if (strcmp(out->keys[j], tokens[i]) == 0) {
        return ST_SYNTAX;
      }
    }
    if (out->count >= MAX_PARAMS) {
      return ST_SYNTAX;
    }
    status = lex_copy_token(out->keys[out->count], MAX_KEY, tokens[i]);
    if (status == ST_OK) {
      status = lex_copy_token(out->values[out->count], MAX_VALUE, equal + 1);
    }
    if (status != ST_OK) {
      return status;
    }
    out->count++;
  }
  return ST_OK;
}

StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out)
{
  const char *digits = text;
  int sign = 1;
  if (*digits == '+' || *digits == '-') {
    if (*digits == '-') {
      sign = -1;
    }
    digits++;
  }
  if (*digits == '\0') {
    return ST_SYNTAX;
  }
  size_t length = strlen(digits);
  if (length > 18) {
    return ST_BOUNDS;
  }
  int64_t value = 0;
  for (size_t i = 0; i < length; i++) {
    if (!isdigit((unsigned char)digits[i])) {
      return ST_SYNTAX;
    }
    value = value * 10 + (digits[i] - '0');
  }
  value *= sign;
  if (value < low || value > high) {
    return ST_BOUNDS;
  }
  *out = value;
  return ST_OK;
}

const char *lex_get(const ParsedLine *line, const char *key)
{
  for (int i = 0; i < line->count; i++) {
    if (strcmp(line->keys[i], key) == 0) {
      return line->values[i];
    }
  }
  return NULL;
}

StatusCode lex_require_params(const ParsedLine *line, const char *allowed[], int allowed_count,
                              const char *required[], int required_count)
{
  for (int i = 0; i < line->count; i++) {
    bool accepted = false;
    for (int j = 0; j < allowed_count; j++) {
      if (strcmp(line->keys[i], allowed[j]) == 0) {
        accepted = true;
        break;
      }
    }
    if (!accepted) {
      return ST_BAD_ARG;
    }
  }
  for (int i = 0; i < required_count; i++) {
    if (lex_get(line, required[i]) == NULL) {
      return ST_BAD_ARG;
    }
  }
  return ST_OK;
}

StatusCode lex_text_param(const ParsedLine *line, const char *key, const char *choices[],
                          int choice_count, const char *fallback, char out[8])
{
  const char *raw = lex_get(line, key);
  if (raw == NULL) {
    raw = fallback;
  }
  if (raw == NULL || strlen(raw) >= 8) {
    return ST_BAD_ARG;
  }
  char lower[8];
  memcpy(lower, raw, strlen(raw) + 1);
  lex_lower(lower);
  for (int i = 0; i < choice_count; i++) {
    if (strcmp(lower, choices[i]) == 0) {
      memcpy(out, lower, strlen(lower) + 1);
      return ST_OK;
    }
  }
  return ST_BAD_ARG;
}

StatusCode lex_optional_int(const ParsedLine *line, const char *key, int64_t low,
                            int64_t high, int64_t fallback, int64_t *out)
{
  const char *raw = lex_get(line, key);
  if (raw == NULL) {
    *out = fallback;
    return ST_OK;
  }
  return lex_decode_int(raw, low, high, out);
}

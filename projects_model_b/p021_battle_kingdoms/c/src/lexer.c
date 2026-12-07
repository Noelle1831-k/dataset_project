#include "common.h"

char g_error[24] = "";

void lex_set_error(const char *code) {
  snprintf(g_error, sizeof(g_error), "%s", code);
}

int lex_tokenize(const char *line, Tokens *out) {
  out->count = 0;
  const char *cursor = line;
  while (*cursor != '\0' && out->count < BK_TOKEN_MAX) {
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
      cursor++;
    }
    if (*cursor == '\0') {
      break;
    }
    int width = 0;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
      if (width < BK_TOKEN_LEN - 1) {
        out->items[out->count][width++] = *cursor;
      }
      cursor++;
    }
    out->items[out->count][width] = '\0';
    out->count++;
  }
  return ST_OK;
}

int lex_require_args(const Tokens *tokens, int expected) {
  if (tokens->count != expected) {
    lex_set_error("ARG_COUNT");
    return ST_BAD_ARG;
  }
  return ST_OK;
}

int lex_name(const char *token, char out[BK_NAME_LEN + 1]) {
  size_t length = strlen(token);
  if (length == 0 || length > BK_NAME_LEN) {
    lex_set_error("NAME");
    return ST_BAD_ARG;
  }
  if (!isalpha((unsigned char)token[0])) {
    lex_set_error("NAME");
    return ST_BAD_ARG;
  }
  for (size_t index = 0; index < length; index++) {
    char ch = token[index];
    if (!(isalnum((unsigned char)ch) || ch == '_')) {
      lex_set_error("NAME");
      return ST_BAD_ARG;
    }
    out[index] = (char)tolower((unsigned char)ch);
  }
  out[length] = '\0';
  return ST_OK;
}

int lex_int(const char *token, int64_t low, int64_t high, int64_t *out) {
  if (*token == '\0') {
    lex_set_error("INT");
    return ST_BAD_ARG;
  }
  int64_t value = 0;
  for (const char *cursor = token; *cursor != '\0'; cursor++) {
    if (!isdigit((unsigned char)*cursor)) {
      lex_set_error("INT");
      return ST_BAD_ARG;
    }
    value = value * 10 + (*cursor - '0');
    if (value > high) {
      lex_set_error("RANGE");
      return ST_BAD_ARG;
    }
  }
  if (value < low) {
    lex_set_error("RANGE");
    return ST_BAD_ARG;
  }
  *out = value;
  return ST_OK;
}

int lex_choice(const char *token, const char *const *allowed, int count, char *out) {
  char upper[BK_TOKEN_LEN];
  size_t length = strlen(token);
  if (length >= sizeof(upper)) {
    lex_set_error("SYNTAX");
    return ST_BAD_ARG;
  }
  for (size_t index = 0; index < length; index++) {
    upper[index] = (char)toupper((unsigned char)token[index]);
  }
  upper[length] = '\0';
  for (int index = 0; index < count; index++) {
    if (strcmp(upper, allowed[index]) == 0) {
      strcpy(out, upper);
      return ST_OK;
    }
  }
  lex_set_error("SYNTAX");
  return ST_BAD_ARG;
}

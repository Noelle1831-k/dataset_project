#include "common.h"

const char *lex_status_text(StatusCode status) {
  switch (status) {
    case ST_OK:
      return "OK";
    case ST_SYNTAX:
      return "ERR SYNTAX";
    case ST_BAD_ARG:
      return "ERR ARG";
    case ST_DUP:
      return "ERR DUP";
    case ST_NOT_FOUND:
      return "ERR NOT_FOUND";
    case ST_EMPTY:
      return "ERR EMPTY";
    case ST_LIMIT:
      return "ERR LIMIT";
  }
  return "ERR SYNTAX";
}

void lex_upper(char *text) {
  for (int i = 0; text[i] != '\0'; i++) {
    text[i] = (char)toupper((unsigned char)text[i]);
  }
}

void lex_lower(char *text) {
  for (int i = 0; text[i] != '\0'; i++) {
    text[i] = (char)tolower((unsigned char)text[i]);
  }
}

int lex_split(const char *raw, char (*tokens)[MAX_TOKEN_LEN], int max_tokens) {
  int count = 0;
  const char *cursor = raw;
  while (*cursor != '\0') {
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
      cursor++;
    }
    if (*cursor == '\0') {
      break;
    }
    if (count >= max_tokens) {
      break;
    }
    int used = 0;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
      if (used < MAX_TOKEN_LEN - 1) {
        tokens[count][used] = *cursor;
        used++;
      }
      cursor++;
    }
    tokens[count][used] = '\0';
    count++;
  }
  return count;
}

int lex_parse(const char *raw, Line *out) {
  char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
  int count = lex_split(raw, tokens, MAX_TOKENS);
  if (count == 0) {
    return -1;
  }
  if (tokens[0][0] == '#') {
    return -1;
  }
  memset(out, 0, sizeof(*out));
  snprintf(out->verb, sizeof(out->verb), "%s", tokens[0]);
  lex_upper(out->verb);
  out->argc = count - 1;
  for (int i = 1; i < count; i++) {
    snprintf(out->args[i - 1], MAX_TOKEN_LEN, "%s", tokens[i]);
  }
  return out->argc;
}

bool lex_valid_id(const char *text) {
  size_t length = strlen(text);
  if (length == 0 || length > 12) {
    return false;
  }
  if (!isalpha((unsigned char)text[0])) {
    return false;
  }
  for (size_t i = 1; i < length; i++) {
    char ch = text[i];
    if (!isalnum((unsigned char)ch) && ch != '_') {
      return false;
    }
  }
  return true;
}

bool lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out) {
  if (text == NULL || *text == '\0') {
    return false;
  }
  size_t start = 0;
  if (text[0] == '+' || text[0] == '-') {
    start = 1;
  }
  if (text[start] == '\0') {
    return false;
  }
  for (size_t i = start; text[i] != '\0'; i++) {
    if (!isdigit((unsigned char)text[i])) {
      return false;
    }
  }
  int64_t value = strtoll(text, NULL, 10);
  if (value < low || value > high) {
    return false;
  }
  *out = value;
  return true;
}

StatusCode lex_arity(const Line *line, int expected) {
  if (line->argc != expected) {
    return ST_SYNTAX;
  }
  return ST_OK;
}

#include "app.h"

const char *g_err = "ERR ARG";

void set_error(const char *code) {
  g_err = code;
}

int parse_int(const char *token, long long *out) {
  if (token == NULL) {
    set_error("ERR SYNTAX");
    return 0;
  }
  const char *ptr = token;
  if (*ptr == '+') {
    ptr += 1;
  }
  if (*ptr == '\0') {
    set_error("ERR ARG");
    return 0;
  }
  long long value = 0;
  while (*ptr != '\0') {
    char ch = *ptr;
    if (ch < '0' || ch > '9') {
      set_error("ERR ARG");
      return 0;
    }
    long long digit = (long long)(ch - '0');
    if (value > (LLONG_MAX - digit) / 10) {
      set_error("ERR RANGE");
      return 0;
    }
    value = value * 10 + digit;
    ptr += 1;
  }
  *out = value;
  return 1;
}

int parse_bounded(const char *token, long long low, long long high, long long *out) {
  long long value = 0;
  if (!parse_int(token, &value)) {
    return 0;
  }
  if (value < low || value > high) {
    set_error("ERR RANGE");
    return 0;
  }
  *out = value;
  return 1;
}

int parse_word(const char *token, const char *code, size_t max_len, int digits) {
  if (token == NULL) {
    set_error(code);
    return 0;
  }
  size_t len = strlen(token);
  if (len < 1 || len > max_len) {
    set_error(code);
    return 0;
  }
  size_t idx = 0;
  while (idx < len) {
    char ch = token[idx];
    if (ch >= 'a' && ch <= 'z') {
      idx += 1;
      continue;
    }
    if (digits && ch >= '0' && ch <= '9') {
      idx += 1;
      continue;
    }
    set_error(code);
    return 0;
  }
  return 1;
}

int expect_arity(size_t actual, size_t wanted) {
  if (actual != wanted) {
    set_error("ERR SYNTAX");
    return 0;
  }
  return 1;
}

int split_tokens(char *line, char **tokens, size_t max_tokens) {
  size_t count = 0;
  char *ptr = line;
  while (*ptr != '\0') {
    while (*ptr == ' ' || *ptr == '\t' || *ptr == '\r' || *ptr == '\n') {
      ptr += 1;
    }
    if (*ptr == '\0') {
      break;
    }
    if (count >= max_tokens) {
      break;
    }
    tokens[count] = ptr;
    count += 1;
    while (*ptr != '\0' && *ptr != ' ' && *ptr != '\t' && *ptr != '\r' &&
           *ptr != '\n') {
      ptr += 1;
    }
    if (*ptr != '\0') {
      *ptr = '\0';
      ptr += 1;
    }
  }
  return (int)count;
}

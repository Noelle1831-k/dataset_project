#include "app.h"

int is_space_char(char ch) {
  if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
    return 1;
  }
  if (ch == '\v' || ch == '\f') {
    return 1;
  }
  return 0;
}

int token_eq_ci(const char *left, const char *right) {
  size_t i = 0;
  while (left[i] != '\0' && right[i] != '\0') {
    char a = left[i];
    char b = right[i];
    if (a >= 'a' && a <= 'z') {
      a = (char)(a - 'a' + 'A');
    }
    if (b >= 'a' && b <= 'z') {
      b = (char)(b - 'a' + 'A');
    }
    if (a != b) {
      return 0;
    }
    i += 1;
  }
  return left[i] == '\0' && right[i] == '\0';
}

int split_tokens(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
  int count = 0;
  const char *cursor = line;
  while (*cursor != '\0' && count < max_tokens) {
    while (*cursor != '\0' && is_space_char(*cursor)) {
      cursor += 1;
    }
    if (*cursor == '\0') {
      break;
    }
    int length = 0;
    while (*cursor != '\0' && !is_space_char(*cursor)) {
      if (length < MAX_TOKEN - 1) {
        tokens[count][length] = *cursor;
        length += 1;
      }
      cursor += 1;
    }
    tokens[count][length] = '\0';
    count += 1;
  }
  return count;
}

ParseStatus parse_bounded(const char *token, long long low, long long high, long long *out) {
  *out = 0;
  if (token == NULL || token[0] == '\0') {
    return PARSE_SYNTAX;
  }
  size_t start = 0;
  long long sign = 1;
  if (token[0] == '+' || token[0] == '-') {
    start = 1;
    if (token[0] == '-') {
      sign = -1;
    }
  }
  if (token[start] == '\0') {
    return PARSE_SYNTAX;
  }
  long long value = 0;
  for (size_t i = start; token[i] != '\0'; i += 1) {
    char ch = token[i];
    if (ch < '0' || ch > '9') {
      return PARSE_SYNTAX;
    }
    value = value * 10 + (ch - '0');
    if (value > 1000000000000LL) {
      return PARSE_RANGE;
    }
  }
  value *= sign;
  if (value < low || value > high) {
    return PARSE_RANGE;
  }
  *out = value;
  return PARSE_OK;
}

void normalize_kind(const char *token, char out[MAX_KIND]) {
  out[0] = '\0';
  if (token_eq_ci(token, "FILE")) {
    strncpy(out, "FILE", MAX_KIND - 1);
  } else if (token_eq_ci(token, "APP")) {
    strncpy(out, "APP", MAX_KIND - 1);
  } else if (token_eq_ci(token, "SYS")) {
    strncpy(out, "SYS", MAX_KIND - 1);
  }
  out[MAX_KIND - 1] = '\0';
}

int normalize_hash(const char *token, char out[MAX_HASH]) {
  size_t length = strlen(token);
  if (length < 4 || length > 16) {
    return 0;
  }
  for (size_t i = 0; i < length; i += 1) {
    char ch = token[i];
    if (ch >= 'A' && ch <= 'F') {
      ch = (char)(ch - 'A' + 'a');
    }
    int hex = (ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'f');
    if (!hex) {
      return 0;
    }
    out[i] = ch;
  }
  out[length] = '\0';
  return 1;
}

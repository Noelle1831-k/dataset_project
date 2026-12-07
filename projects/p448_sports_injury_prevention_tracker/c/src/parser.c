#include "app.h"

static bool is_separator(char ch) {
  return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

int tokenize(char *line, char *tokens[], int max_tokens) {
  int count = 0;
  char *cursor = line;
  while (*cursor != '\0') {
    while (is_separator(*cursor)) {
      cursor += 1;
    }
    if (*cursor == '\0') {
      break;
    }
    if (count >= max_tokens) {
      break;
    }
    tokens[count] = cursor;
    count += 1;
    while (*cursor != '\0' && !is_separator(*cursor)) {
      cursor += 1;
    }
    if (*cursor != '\0') {
      *cursor = '\0';
      cursor += 1;
    }
  }
  return count;
}

bool is_name(const char *token) {
  size_t length = strlen(token);
  size_t index;
  if (length == 0 || length > 31) {
    return false;
  }
  for (index = 0; index < length; index += 1) {
    char ch = token[index];
    bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
    bool digit = ch >= '0' && ch <= '9';
    if (!alpha && !digit && ch != '_' && ch != '-') {
      return false;
    }
  }
  return true;
}

bool parse_int(const char *token, int low, int high, int *out) {
  size_t length = strlen(token);
  size_t pos = 0;
  int sign = 1;
  long long value = 0;
  if (length == 0 || length > 12) {
    return false;
  }
  if (token[pos] == '-') {
    sign = -1;
    pos += 1;
  } else if (token[pos] == '+') {
    pos += 1;
  }
  if (pos >= length) {
    return false;
  }
  while (pos < length) {
    char ch = token[pos];
    if (ch < '0' || ch > '9') {
      return false;
    }
    value = value * 10 + (long long)(ch - '0');
    pos += 1;
  }
  value *= sign;
  if (value < low || value > high) {
    return false;
  }
  *out = (int)value;
  return true;
}

void command_of(const char *token, char *out, int cap) {
  int index = 0;
  while (token[index] != '\0' && index < cap - 1) {
    char ch = token[index];
    if (ch >= 'a' && ch <= 'z') {
      ch = (char)(ch - 'a' + 'A');
    }
    out[index] = ch;
    index += 1;
  }
  out[index] = '\0';
}

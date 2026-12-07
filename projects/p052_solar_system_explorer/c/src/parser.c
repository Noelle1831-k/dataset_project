#include "app.h"

#include <ctype.h>

int tokenize(const char *line, char tokens[][TOKEN_MAX], int max_tokens) {
  int count = 0;
  const char *cursor = line;
  while (*cursor != '\0') {
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
      cursor += 1;
    }
    if (*cursor == '\0') {
      break;
    }
    if (count >= max_tokens) {
      break;
    }
    int length = 0;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
      if (length < TOKEN_MAX - 1) {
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

int parse_integer(const char *text, long long *out) {
  if (text == NULL || text[0] == '\0') {
    return 0;
  }
  size_t start = 0;
  int negative = 0;
  if (text[0] == '-') {
    negative = 1;
    start = 1;
    if (text[1] == '\0') {
      return 0;
    }
  }
  for (size_t i = start; text[i] != '\0'; i += 1) {
    if (text[i] < '0' || text[i] > '9') {
      return 0;
    }
  }
  size_t digits = strlen(text) - start;
  if (digits > 1 && text[start] == '0') {
    return 0;
  }
  long long value = 0;
  for (size_t i = start; text[i] != '\0'; i += 1) {
    value = value * 10 + (long long)(text[i] - '0');
  }
  *out = negative ? -value : value;
  return 1;
}

int parse_range(const char *text, int low, int high, int *out) {
  long long value = 0;
  if (!parse_integer(text, &value)) {
    return 0;
  }
  if (value < low || value > high) {
    return 0;
  }
  *out = (int)value;
  return 1;
}

int valid_id(const char *text) {
  if (text == NULL) {
    return 0;
  }
  size_t len = strlen(text);
  if (len < 1 || len > 8) {
    return 0;
  }
  if (text[0] < 'a' || text[0] > 'z') {
    return 0;
  }
  for (size_t i = 1; i < len; i += 1) {
    char ch = text[i];
    bool lower = ch >= 'a' && ch <= 'z';
    bool digit = ch >= '0' && ch <= '9';
    if (!lower && !digit) {
      return 0;
    }
  }
  return 1;
}

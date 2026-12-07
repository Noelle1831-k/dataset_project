#include "app.h"

static int is_space_char(char ch) {
  if (ch == ' ' || ch == '\t' || ch == '\r') {
    return 1;
  }
  if (ch == '\n' || ch == '\v' || ch == '\f') {
    return 1;
  }
  return 0;
}

int split_fields(const char *line, char fields[][FIELD_MAX], int max_fields) {
  int count = 0;
  int i = 0;
  while (line[i] != '\0') {
    while (line[i] != '\0' && is_space_char(line[i])) {
      i++;
    }
    if (line[i] == '\0') {
      break;
    }
    int len = 0;
    while (line[i] != '\0' && !is_space_char(line[i])) {
      if (count < max_fields && len < FIELD_MAX - 1) {
        fields[count][len] = line[i];
        len++;
      }
      i++;
    }
    if (count < max_fields) {
      fields[count][len] = '\0';
    }
    count++;
  }
  return count;
}

int parse_int(const char *token, int lo, int hi, int *out) {
  if (token == NULL) {
    return 0;
  }
  int length = (int)strlen(token);
  if (length == 0 || length > 12) {
    return 0;
  }
  int start = 0;
  if (token[0] == '-') {
    start = 1;
  }
  if (start >= length) {
    return 0;
  }
  long long value = 0;
  for (int i = start; i < length; i++) {
    char ch = token[i];
    if (ch < '0' || ch > '9') {
      return 0;
    }
    value = value * 10 + (ch - '0');
  }
  if (start == 1) {
    value = -value;
  }
  if (value < lo || value > hi) {
    return 0;
  }
  *out = (int)value;
  return 1;
}

int valid_ident(const char *token) {
  if (token == NULL) {
    return 0;
  }
  int length = (int)strlen(token);
  if (length == 0 || length > MAX_IDENT_LEN) {
    return 0;
  }
  for (int i = 0; i < length; i++) {
    char ch = token[i];
    if (ch >= 'a' && ch <= 'z') {
      continue;
    }
    if (ch >= 'A' && ch <= 'Z') {
      continue;
    }
    if (ch >= '0' && ch <= '9') {
      continue;
    }
    if (ch == '_' || ch == '-') {
      continue;
    }
    return 0;
  }
  return 1;
}

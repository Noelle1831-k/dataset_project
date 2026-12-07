#include "app.h"

int split_line(char *line, char *tokens[], int max_tokens) {
  int count = 0;
  size_t i = 0;
  size_t len = strlen(line);
  while (i < len) {
    while (i < len && isspace((unsigned char)line[i])) {
      i += 1;
    }
    if (i >= len) {
      break;
    }
    if (count >= max_tokens) {
      break;
    }
    tokens[count] = &line[i];
    count += 1;
    while (i < len && !isspace((unsigned char)line[i])) {
      i += 1;
    }
    if (i < len) {
      line[i] = '\0';
      i += 1;
    }
  }
  return count;
}

bool parse_int(const char *text, int *out) {
  int len = (int)strlen(text);
  if (len == 0 || len > 12) {
    return false;
  }
  int start = 0;
  if (text[0] == '-') {
    if (len == 1) {
      return false;
    }
    start = 1;
  }
  int i = start;
  while (i < len) {
    if (text[i] < '0' || text[i] > '9') {
      return false;
    }
    i += 1;
  }
  long long value = 0;
  for (i = start; i < len; i += 1) {
    value = value * 10 + (text[i] - '0');
  }
  if (start == 1) {
    value = -value;
  }
  if (value < -1000000LL || value > 1000000LL) {
    return false;
  }
  *out = (int)value;
  return true;
}

bool parse_positive(const char *text, int *out) {
  int value = 0;
  if (!parse_int(text, &value) || value <= 0) {
    return false;
  }
  *out = value;
  return true;
}

bool parse_non_negative(const char *text, int *out) {
  int value = 0;
  if (!parse_int(text, &value) || value < 0) {
    return false;
  }
  *out = value;
  return true;
}

bool valid_name(const char *text) {
  int len = (int)strlen(text);
  if (len == 0 || len > MAX_NAME) {
    return false;
  }
  int i = 0;
  while (i < len) {
    char ch = text[i];
    bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
    bool digit = ch >= '0' && ch <= '9';
    if (!letter && !digit && ch != '_' && ch != '-') {
      return false;
    }
    i += 1;
  }
  return true;
}

void upper_text(char *text) {
  int i = 0;
  while (text[i] != '\0') {
    text[i] = (char)toupper((unsigned char)text[i]);
    i += 1;
  }
}

void lower_text(char *text) {
  int i = 0;
  while (text[i] != '\0') {
    text[i] = (char)tolower((unsigned char)text[i]);
    i += 1;
  }
}

void copy_text(char *dst, size_t cap, const char *src) {
  size_t len = strlen(src);
  if (cap == 0) {
    return;
  }
  if (len >= cap) {
    len = cap - 1;
  }
  memcpy(dst, src, len);
  dst[len] = '\0';
}

#include "app.h"

#define INT_LIMIT 1000000000LL

int split_line(char *line, char **toks, int max_toks) {
  int count = 0;
  char *p = line;
  while (*p != '\0') {
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
      p += 1;
    }
    if (*p == '\0') {
      break;
    }
    if (count >= max_toks) {
      break;
    }
    toks[count] = p;
    count += 1;
    while (*p != '\0' && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n') {
      p += 1;
    }
    if (*p != '\0') {
      *p = '\0';
      p += 1;
    }
  }
  return count;
}

bool valid_name(const char *tok, int maxlen) {
  size_t len = strlen(tok);
  if (len < 1 || len > (size_t)maxlen) {
    return false;
  }
  size_t i = 0;
  while (i < len) {
    char ch = tok[i];
    bool upper = ch >= 'A' && ch <= 'Z';
    bool lower = ch >= 'a' && ch <= 'z';
    bool digit = ch >= '0' && ch <= '9';
    if (!(upper || lower || digit || ch == '_')) {
      return false;
    }
    i += 1;
  }
  return true;
}

bool valid_id(const char *tok) {
  return valid_name(tok, 8);
}

bool valid_project(const char *tok) {
  return valid_name(tok, 10);
}

bool valid_assignee(const char *tok) {
  return valid_name(tok, 12);
}

int status_index(const char *tok) {
  if (strcmp(tok, "TODO") == 0) {
    return 0;
  }
  if (strcmp(tok, "DOING") == 0) {
    return 1;
  }
  if (strcmp(tok, "DONE") == 0) {
    return 2;
  }
  return -1;
}

bool valid_status(const char *tok) {
  return status_index(tok) >= 0;
}

bool parse_int_strict(const char *tok, long long *out) {
  size_t len = strlen(tok);
  if (len == 0) {
    return false;
  }
  size_t i = 0;
  bool neg = false;
  if (tok[0] == '-') {
    neg = true;
    i = 1;
  } else if (tok[0] == '+') {
    i = 1;
  }
  if (i >= len) {
    return false;
  }
  long long acc = 0;
  while (i < len) {
    char ch = tok[i];
    if (ch < '0' || ch > '9') {
      return false;
    }
    long long digit = ch - '0';
    if (acc > (INT_LIMIT - digit) / 10) {
      return false;
    }
    acc = acc * 10 + digit;
    i += 1;
  }
  *out = neg ? -acc : acc;
  return true;
}

bool parse_range(const char *tok, int lo, int hi, int *out) {
  long long value = 0;
  if (!parse_int_strict(tok, &value)) {
    return false;
  }
  if (value < lo || value > hi) {
    return false;
  }
  *out = (int)value;
  return true;
}

#include "app.h"

#include <ctype.h>

int tokenize_line(const char *line, Tokens *tokens) {
  int count = 0;
  const char *p = line;
  while (*p != '\0' && count < MAX_TOKENS) {
    while (*p != '\0' && isspace((unsigned char)*p)) {
      p += 1;
    }
    if (*p == '\0') {
      break;
    }
    int len = 0;
    while (*p != '\0' && !isspace((unsigned char)*p)) {
      if (len < TOKEN_LEN - 1) {
        tokens->items[count][len] = *p;
        len += 1;
      }
      p += 1;
    }
    tokens->items[count][len] = '\0';
    count += 1;
  }
  tokens->count = count;
  return count;
}

bool is_int(const char *tok) {
  if (tok == NULL || tok[0] == '\0') {
    return false;
  }
  size_t i = 0;
  if (tok[0] == '-' || tok[0] == '+') {
    i = 1;
    if (tok[i] == '\0') {
      return false;
    }
  }
  while (tok[i] != '\0') {
    if (!isdigit((unsigned char)tok[i])) {
      return false;
    }
    i += 1;
  }
  return true;
}

bool parse_uint(const char *tok, long long *out) {
  if (tok == NULL || tok[0] == '\0' || tok[0] == '-') {
    return false;
  }
  if (!is_int(tok)) {
    return false;
  }
  size_t i = (tok[0] == '+') ? 1 : 0;
  long long value = 0;
  while (tok[i] != '\0') {
    if (value > 100000000000000000LL) {
      value = 1000000000000000000LL;
    } else {
      value = value * 10 + (tok[i] - '0');
    }
    i += 1;
  }
  *out = value;
  return true;
}

int parse_side(const char *tok) {
  if (tok != NULL && strcmp(tok, "*") == 0) {
    return -1;
  }
  long long value = 0;
  if (!parse_uint(tok, &value) || value > 1) {
    return -2;
  }
  return (int)value;
}

int parse_kind(const char *tok) {
  if (tok != NULL && strcmp(tok, "*") == 0) {
    return -1;
  }
  long long value = 0;
  if (!parse_uint(tok, &value) || value > 2) {
    return -2;
  }
  return (int)value;
}

bool valid_id(const char *tok) {
  if (tok == NULL || tok[0] == '\0') {
    return false;
  }
  if (strlen(tok) > 16) {
    return false;
  }
  size_t i = 0;
  while (tok[i] != '\0') {
    char ch = tok[i];
    if (!isalnum((unsigned char)ch) && ch != '_') {
      return false;
    }
    i += 1;
  }
  return true;
}

bool in_bounds(long long value, long long lo, long long hi) {
  return value >= lo && value <= hi;
}

int chebyshev(int x0, int y0, int x1, int y1) {
  int dx = x0 > x1 ? x0 - x1 : x1 - x0;
  int dy = y0 > y1 ? y0 - y1 : y1 - y0;
  return dx > dy ? dx : dy;
}

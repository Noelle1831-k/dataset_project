#include "app.h"

/* Line tokenizer and strict integer argument validation helpers. */

void trim_line(char *line) {
  if (line == NULL) {
    return;
  }
  size_t len = strlen(line);
  while (len > 0) {
    char tail = line[len - 1];
    if (tail == '\n' || tail == '\r' || tail == ' ' || tail == '\t') {
      line[len - 1] = '\0';
      len--;
    } else {
      break;
    }
  }
  size_t start = 0;
  while (line[start] == ' ' || line[start] == '\t') {
    start++;
  }
  if (start > 0) {
    size_t i = 0;
    while (line[start + i] != '\0') {
      line[i] = line[start + i];
      i++;
    }
    line[i] = '\0';
  }
}

int tokenize_line(const char *line, char tokens[][TOKEN_MAX], int max_tokens) {
  int count = 0;
  int i = 0;
  while (line[i] != '\0') {
    while (line[i] == ' ' || line[i] == '\t') {
      i++;
    }
    if (line[i] == '\0') {
      break;
    }
    if (count >= max_tokens) {
      break;
    }
    int pos = 0;
    while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t') {
      if (pos < TOKEN_MAX - 1) {
        tokens[count][pos] = line[i];
        pos++;
      }
      i++;
    }
    tokens[count][pos] = '\0';
    count++;
  }
  return count;
}

bool parse_int_token(const char *tok, long long *out) {
  if (tok == NULL || tok[0] == '\0') {
    return false;
  }
  int i = 0;
  long long sign = 1;
  if (tok[0] == '-') {
    sign = -1;
    i = 1;
  }
  if (tok[i] == '\0') {
    return false;
  }
  long long value = 0;
  while (tok[i] != '\0') {
    char ch = tok[i];
    if (ch < '0' || ch > '9') {
      return false;
    }
    value = value * 10 + (ch - '0');
    i++;
  }
  *out = sign * value;
  return true;
}

bool parse_non_negative_token(const char *tok, long long *out) {
  long long value = 0;
  if (!parse_int_token(tok, &value)) {
    return false;
  }
  if (value < 0) {
    return false;
  }
  *out = value;
  return true;
}

bool parse_bounds_token(const char *tok, long long lo, long long hi, long long *out) {
  long long value = 0;
  if (!parse_int_token(tok, &value)) {
    return false;
  }
  if (value < lo || value > hi) {
    return false;
  }
  *out = value;
  return true;
}

bool name_is_valid(const char *tok) {
  size_t len = strlen(tok);
  if (len < 1 || len > 24) {
    return false;
  }
  size_t i = 0;
  while (i < len) {
    char ch = tok[i];
    bool lower = ch >= 'a' && ch <= 'z';
    bool upper = ch >= 'A' && ch <= 'Z';
    bool digit = ch >= '0' && ch <= '9';
    if (!(lower || upper || digit || ch == '_')) {
      return false;
    }
    i++;
  }
  return true;
}

long long clamp_ll(long long value, long long lo, long long hi) {
  if (value < lo) {
    return lo;
  }
  if (value > hi) {
    return hi;
  }
  return value;
}

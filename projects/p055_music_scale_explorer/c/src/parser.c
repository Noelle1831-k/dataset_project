#include "app.h"

static int is_space_char(char ch) {
  return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

void copy_text(char *dst, size_t cap, const char *src) {
  size_t i = 0;
  if (cap == 0) {
    return;
  }
  while (src[i] != '\0' && i + 1 < cap) {
    dst[i] = src[i];
    i += 1;
  }
  dst[i] = '\0';
}

int tokenize(const char *line, char tokens[][TOKEN_LEN], int max_tokens) {
  int count = 0;
  size_t pos = 0;
  while (line[pos] != '\0') {
    while (line[pos] != '\0' && is_space_char(line[pos])) {
      pos += 1;
    }
    if (line[pos] == '\0') {
      break;
    }
    size_t start = pos;
    while (line[pos] != '\0' && !is_space_char(line[pos])) {
      pos += 1;
    }
    size_t len = pos - start;
    if (count < max_tokens) {
      size_t keep = len;
      if (keep >= TOKEN_LEN) {
        keep = TOKEN_LEN - 1;
      }
      size_t k = 0;
      while (k < keep) {
        tokens[count][k] = line[start + k];
        k += 1;
      }
      tokens[count][keep] = '\0';
    }
    count += 1;
  }
  return count;
}

int parse_int_token(const char *tok, long long *out) {
  size_t pos = 0;
  long long sign = 1;
  if (tok[0] == '\0') {
    return 0;
  }
  if (tok[0] == '-') {
    sign = -1;
    pos = 1;
  } else if (tok[0] == '+') {
    pos = 1;
  }
  if (tok[pos] == '\0') {
    return 0;
  }
  size_t i = pos;
  while (tok[i] != '\0') {
    if (tok[i] < '0' || tok[i] > '9') {
      return 0;
    }
    i += 1;
  }
  long long value = 0;
  i = pos;
  while (tok[i] != '\0') {
    value = value * 10 + (tok[i] - '0');
    i += 1;
  }
  *out = sign * value;
  return 1;
}

int is_ident(const char *tok, int max_len) {
  int len = 0;
  int i = 0;
  if (tok[0] == '\0') {
    return 0;
  }
  while (tok[len] != '\0') {
    len += 1;
  }
  if (len > max_len) {
    return 0;
  }
  while (tok[i] != '\0') {
    char ch = tok[i];
    int alnum = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9');
    if (!alnum && ch != '_') {
      return 0;
    }
    i += 1;
  }
  return tok[0] != '_';
}

int parse_degrees_token(const char *tok, int *out, int *count) {
  int used = 0;
  size_t pos = 0;
  if (tok[0] == '\0') {
    return 0;
  }
  while (1) {
    size_t start = pos;
    while (tok[pos] != '\0' && tok[pos] != ',') {
      pos += 1;
    }
    char chunk[TOKEN_LEN];
    size_t len = pos - start;
    if (len >= TOKEN_LEN) {
      return 0;
    }
    size_t k = 0;
    while (k < len) {
      chunk[k] = tok[start + k];
      k += 1;
    }
    chunk[len] = '\0';
    long long value = 0;
    if (!parse_int_token(chunk, &value)) {
      return 0;
    }
    if (value < -1000000 || value > 1000000) {
      return 0;
    }
    if (used >= DEGREE_CAPACITY) {
      return 0;
    }
    out[used] = (int)value;
    used += 1;
    if (tok[pos] == '\0') {
      break;
    }
    pos += 1;
    if (tok[pos] == '\0') {
      return 0;
    }
  }
  *count = used;
  return 1;
}

int check_degrees(const int *values, int count) {
  if (count < 3 || count > 8) {
    return 0;
  }
  if (values[0] != 0) {
    return 0;
  }
  int prev = values[0];
  int i = 1;
  while (i < count) {
    int cur = values[i];
    if (cur < 0 || cur > 11) {
      return 0;
    }
    if (cur <= prev) {
      return 0;
    }
    prev = cur;
    i += 1;
  }
  return 1;
}

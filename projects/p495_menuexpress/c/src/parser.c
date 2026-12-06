#include "app.h"

void copy_field(char *dst, size_t cap, const char *src) {
  size_t n = strlen(src);
  if (n >= cap) {
    n = cap - 1;
  }
  memcpy(dst, src, n);
  dst[n] = '\0';
}

void emit_err(const char *code) {
  printf("ERR %s\n", code);
}

int split_tokens(const char *line, Tokens *out) {
  size_t i = 0;
  out->count = 0;
  while (line[i] != '\0') {
    char ch = line[i];
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
      i += 1;
      continue;
    }
    size_t start = i;
    while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t'
           && line[i] != '\r' && line[i] != '\n') {
      i += 1;
    }
    if (out->count < MAX_TOK) {
      size_t len = i - start;
      if (len >= TOK_CAP) {
        len = TOK_CAP - 1;
      }
      memcpy(out->tok[out->count], line + start, len);
      out->tok[out->count][len] = '\0';
      out->count += 1;
    }
  }
  return out->count;
}

int parse_int(const char *text, long long *value) {
  size_t len = strlen(text);
  if (len == 0) {
    return 0;
  }
  const char *body = text;
  long long sign = 1;
  if (body[0] == '-') {
    sign = -1;
    body += 1;
  } else if (body[0] == '+') {
    return 0;
  }
  size_t body_len = strlen(body);
  if (body_len == 0 || body_len > 10) {
    return 0;
  }
  long long acc = 0;
  size_t i = 0;
  while (i < body_len) {
    char ch = body[i];
    if (ch < '0' || ch > '9') {
      return 0;
    }
    acc = acc * 10 + (long long)(ch - '0');
    i += 1;
  }
  acc *= sign;
  if (acc < -MAX_INT || acc > MAX_INT) {
    return 0;
  }
  *value = acc;
  return 1;
}

static int in_charset(const char *text, const char *allowed, int low, int high) {
  int len = (int)strlen(text);
  if (len < low || len > high) {
    return 0;
  }
  for (int i = 0; i < len; i += 1) {
    if (strchr(allowed, text[i]) == NULL) {
      return 0;
    }
  }
  return 1;
}

int valid_id(const char *text) {
  return in_charset(text, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_", 1, 12);
}

int valid_name(const char *text) {
  return in_charset(text, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-", 1, 16);
}

int valid_tag(const char *text) {
  return in_charset(text, "abcdefghijklmnopqrstuvwxyz0123456789_", 1, 10);
}

int valid_mode(const char *text) {
  return strcmp(text, "delivery") == 0 || strcmp(text, "pickup") == 0;
}

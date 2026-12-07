#include "app.h"

int tokenize(const char *line, Tokens *out) {
  int i = 0;
  out->count = 0;
  while (line[i] != '\0') {
    while (line[i] == ' ' || line[i] == '\t' || line[i] == '\r' || line[i] == '\n') {
      i += 1;
    }
    if (line[i] == '\0') {
      break;
    }
    int len = 0;
    while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t' && line[i] != '\r' && line[i] != '\n') {
      if (len < MAX_TOKEN_LEN - 1) {
        out->items[out->count][len] = line[i];
        len += 1;
      }
      i += 1;
    }
    out->items[out->count][len] = '\0';
    out->count += 1;
    if (out->count >= MAX_TOKENS) {
      break;
    }
  }
  return out->count;
}

int parse_int(const char *tok, int *out) {
  size_t n = strlen(tok);
  if (n == 0) {
    return 0;
  }
  size_t i = 0;
  int sign = 1;
  if (tok[0] == '-') {
    sign = -1;
    i = 1;
  } else if (tok[0] == '+') {
    i = 1;
  }
  if (i >= n) {
    return 0;
  }
  long value = 0;
  size_t digits = 0;
  while (i < n) {
    char ch = tok[i];
    if (ch < '0' || ch > '9') {
      return 0;
    }
    value = value * 10 + (long)(ch - '0');
    if (value > 1000000000L) {
      return 0;
    }
    digits += 1;
    i += 1;
  }
  if (digits == 0) {
    return 0;
  }
  *out = (int)(sign * value);
  return 1;
}

int in_range(int value, int lo, int hi) {
  if (value < lo) {
    return 0;
  }
  if (value > hi) {
    return 0;
  }
  return 1;
}

int parse_word(const char *tok, int max_len, char *out) {
  int size = (int)strlen(tok);
  if (size == 0 || size > max_len) {
    return 0;
  }
  if (size >= NAME_LEN) {
    return 0;
  }
  for (int i = 0; i < size; i += 1) {
    if (tok[i] < '!' || tok[i] > '~') {
      return 0;
    }
  }
  memcpy(out, tok, (size_t)size);
  out[size] = '\0';
  return 1;
}

int parse_id(const char *tok, int *out) {
  int value = 0;
  if (!parse_int(tok, &value)) {
    return 0;
  }
  if (!in_range(value, 1, 999999)) {
    return 0;
  }
  *out = value;
  return 1;
}

const char *state_name(int state) {
  if (state == STATE_DRIFT) {
    return "DRIFT";
  }
  if (state == STATE_SPIN) {
    return "SPIN";
  }
  return "READY";
}

int state_from_name(const char *name) {
  if (strcmp(name, "DRIFT") == 0) {
    return STATE_DRIFT;
  }
  if (strcmp(name, "SPIN") == 0) {
    return STATE_SPIN;
  }
  return STATE_READY;
}

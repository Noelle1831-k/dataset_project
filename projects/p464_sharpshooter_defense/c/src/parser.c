#include "app.h"

const Rifle RIFLES[3] = {
    {"MK1", 2, 6, 7500, 40},
    {"MK2", 3, 9, 8000, 90},
    {"M24", 5, 12, 8500, 160},
};

int tokenize(char *line, char **tokens, int cap) {
  int count = 0;
  bool in_token = false;
  size_t i = 0;
  while (line[i] != '\0') {
    char ch = line[i];
    if (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r') {
      line[i] = '\0';
      in_token = false;
    } else if (!in_token) {
      if (count < cap) {
        tokens[count] = &line[i];
        count += 1;
      }
      in_token = true;
    }
    i += 1;
  }
  return count;
}

bool parse_integer(const char *text, int *out) {
  if (text == NULL || text[0] == '\0') {
    return false;
  }
  int sign = 1;
  size_t i = 0;
  if (text[0] == '+' || text[0] == '-') {
    if (text[0] == '-') {
      sign = -1;
    }
    i = 1;
  }
  if (text[i] == '\0') {
    return false;
  }
  size_t digits = 0;
  long long total = 0;
  while (text[i] != '\0') {
    char ch = text[i];
    if (ch < '0' || ch > '9') {
      return false;
    }
    total = total * 10 + (ch - '0');
    if (total > 100000000LL) {
      return false;
    }
    digits += 1;
    if (digits > 12) {
      return false;
    }
    i += 1;
  }
  *out = (int)(sign * total);
  return true;
}

bool valid_id(const char *text) {
  if (text == NULL) {
    return false;
  }
  size_t len = strlen(text);
  if (len < 1 || len > 16) {
    return false;
  }
  for (size_t i = 0; i < len; i += 1) {
    char ch = text[i];
    bool lower = ch >= 'a' && ch <= 'z';
    bool upper = ch >= 'A' && ch <= 'Z';
    bool digit = ch >= '0' && ch <= '9';
    if (!lower && !upper && !digit && ch != '_') {
      return false;
    }
  }
  return true;
}

int find_rifle(const char *name) {
  if (name == NULL) {
    return -1;
  }
  for (int i = 0; i < 3; i += 1) {
    if (strcmp(RIFLES[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

bool in_bounds(const State *state, int x, int y) {
  if (state == NULL || !state->inited) {
    return false;
  }
  return x >= 0 && x < state->w && y >= 0 && y < state->h;
}

void lines_init(Lines *out) {
  out->count = 0;
}

void lines_put(Lines *out, const char *fmt, ...) {
  if (out->count >= LINE_CAP) {
    return;
  }
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(out->rows[out->count], ROW_LEN, fmt, ap);
  va_end(ap);
  out->count += 1;
}

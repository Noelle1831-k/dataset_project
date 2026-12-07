#include "app.h"

static const char *SLOT_NAMES[4] = {"head", "body", "wings", "tail"};
static const char *COLOR_NAMES[6] = {"red", "blue", "green", "violet", "gold", "silver"};
static const char *PATTERN_NAMES[4] = {"plain", "striped", "spotted", "swirl"};
static const char *METRIC_NAMES[5] = {"power", "agility", "charm", "cost", "total"};

void copy_text(char *dst, size_t cap, const char *src) {
  size_t i = 0;
  if (cap == 0) {
    return;
  }
  while (i + 1 < cap && src[i] != '\0') {
    dst[i] = src[i];
    i += 1;
  }
  dst[i] = '\0';
}

void tokenize(const char *line, TokenList *out) {
  char cur[TOKEN_MAX];
  int length = 0;
  int written = 0;
  out->count = 0;
  for (size_t i = 0;; ++i) {
    char ch = line[i];
    bool end = (ch == '\0');
    bool sep = end || ch == ' ' || ch == '\t' || ch == '\r' ||
               ch == '\n' || ch == '\v' || ch == '\f';
    if (sep) {
      if (length > 0) {
        cur[length] = '\0';
        if (written < MAX_TOKENS) {
          copy_text(out->tokens[written], TOKEN_MAX, cur);
          written += 1;
        }
        length = 0;
      }
      if (end) {
        break;
      }
    } else if (length + 1 < TOKEN_MAX) {
      cur[length] = ch;
      length += 1;
    }
  }
  out->count = written;
}

bool parse_uint(const char *tok, long long *out) {
  if (tok == NULL || tok[0] == '\0') {
    return false;
  }
  long long value = 0;
  for (int i = 0; tok[i] != '\0'; ++i) {
    char ch = tok[i];
    if (ch < '0' || ch > '9') {
      return false;
    }
    if (value > 1000000000LL) {
      value = 1000000001LL;
      continue;
    }
    value = value * 10 + (long long)(ch - '0');
  }
  *out = value;
  return true;
}

bool valid_id(const char *tok) {
  size_t length = strlen(tok);
  if (length < 1 || length > 16) {
    return false;
  }
  if (tok[0] == '_') {
    return false;
  }
  for (size_t i = 0; i < length; ++i) {
    char ch = tok[i];
    bool lower = ch >= 'a' && ch <= 'z';
    bool digit = ch >= '0' && ch <= '9';
    bool under = ch == '_';
    if (!lower && !digit && !under) {
      return false;
    }
  }
  return true;
}

bool valid_name(const char *tok) {
  size_t length = strlen(tok);
  if (length < 1 || length > 12) {
    return false;
  }
  for (size_t i = 0; i < length; ++i) {
    char ch = tok[i];
    bool upper = ch >= 'A' && ch <= 'Z';
    bool lower = ch >= 'a' && ch <= 'z';
    bool digit = ch >= '0' && ch <= '9';
    bool under = ch == '_';
    if (!upper && !lower && !digit && !under) {
      return false;
    }
  }
  return true;
}

int parse_part_checked(const char *tok, char *name, size_t cap, int *quality) {
  const char *sep = strrchr(tok, ':');
  if (sep == NULL) {
    return PART_DOMAIN;
  }
  size_t nlen = (size_t)(sep - tok);
  if (nlen >= cap || nlen > 12) {
    return PART_DOMAIN;
  }
  memcpy(name, tok, nlen);
  name[nlen] = '\0';
  if (!valid_name(name)) {
    return PART_DOMAIN;
  }
  long long value = 0;
  if (!parse_uint(sep + 1, &value)) {
    return PART_INT;
  }
  if (value < 1 || value > 100) {
    *quality = (int)value;
    return PART_RANGE;
  }
  *quality = (int)value;
  return PART_OK;
}

int slot_index(const char *tok) {
  for (int i = 0; i < 4; ++i) {
    if (strcmp(tok, SLOT_NAMES[i]) == 0) {
      return i;
    }
  }
  return -1;
}

int color_index(const char *tok) {
  for (int i = 0; i < 6; ++i) {
    if (strcmp(tok, COLOR_NAMES[i]) == 0) {
      return i;
    }
  }
  return -1;
}

int pattern_index(const char *tok) {
  for (int i = 0; i < 4; ++i) {
    if (strcmp(tok, PATTERN_NAMES[i]) == 0) {
      return i;
    }
  }
  return -1;
}

int metric_index(const char *tok) {
  for (int i = 0; i < 5; ++i) {
    if (strcmp(tok, METRIC_NAMES[i]) == 0) {
      return i;
    }
  }
  return -1;
}

bool in_range(long long value, long long lo, long long hi) {
  return value >= lo && value <= hi;
}

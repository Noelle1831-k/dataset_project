#include "app.h"

static const char *MUSCLE_NAMES[6] = {"chest", "back", "legs", "shoulders", "arms", "core"};

void outputReset(Output *out) {
  out->count = 0;
}

void outputAdd(Output *out, const char *fmt, ...) {
  va_list ap;
  if (out->count >= MAX_OUT) {
    return;
  }
  va_start(ap, fmt);
  vsnprintf(out->lines[out->count], OUT_LEN, fmt, ap);
  va_end(ap);
  out->count += 1;
}

int splitLine(const char *line, char tokens[][TOK_LEN], int maxTokens) {
  int count = 0;
  int len = 0;
  size_t i = 0;
  char cur[TOK_LEN];
  while (true) {
    char ch = line[i];
    bool isSpace = ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n'
                   || ch == '\v' || ch == '\f';
    if (ch == '\0' || isSpace) {
      if (len > 0) {
        cur[len] = '\0';
        if (count < maxTokens) {
          strcpy(tokens[count], cur);
          count += 1;
        }
        len = 0;
      }
      if (ch == '\0') {
        break;
      }
    } else if (len < TOK_LEN - 1) {
      cur[len] = ch;
      len += 1;
    }
    i += 1;
  }
  return count;
}

int parseLong(const char *tok, long long *out) {
  size_t start = 0;
  size_t i = 0;
  size_t len = strlen(tok);
  if (len == 0) {
    return 0;
  }
  if (tok[0] == '+' || tok[0] == '-') {
    start = 1;
  }
  if (start >= len) {
    return 0;
  }
  for (i = start; i < len; i += 1) {
    if (tok[i] < '0' || tok[i] > '9') {
      return 0;
    }
  }
  *out = strtoll(tok, NULL, 10);
  return 1;
}

int inRange(long long value, long long low, long long high) {
  return value >= low && value <= high;
}

int validId(const char *text) {
  size_t i = 0;
  size_t len = strlen(text);
  if (len == 0 || len > 16) {
    return 0;
  }
  for (i = 0; i < len; i += 1) {
    char ch = text[i];
    bool lower = ch >= 'a' && ch <= 'z';
    bool digit = ch >= '0' && ch <= '9';
    if (!lower && !digit && ch != '_' && ch != '-') {
      return 0;
    }
  }
  return 1;
}

int parseMuscle(const char *text, char *out) {
  int i = 0;
  for (i = 0; i < 6; i += 1) {
    if (strcmp(text, MUSCLE_NAMES[i]) == 0) {
      strcpy(out, text);
      return 1;
    }
  }
  return 0;
}

int parseEquip(const char *text, int *out) {
  if (strcmp(text, "none") == 0) {
    *out = 0;
    return 1;
  }
  if (strcmp(text, "dumbbell") == 0) {
    *out = 1;
    return 1;
  }
  if (strcmp(text, "barbell") == 0) {
    *out = 2;
    return 1;
  }
  if (strcmp(text, "machine") == 0) {
    *out = 3;
    return 1;
  }
  return 0;
}

int parseLevel(const char *text, int *out) {
  if (strcmp(text, "beginner") == 0) {
    *out = 1;
    return 1;
  }
  if (strcmp(text, "intermediate") == 0) {
    *out = 2;
    return 1;
  }
  if (strcmp(text, "advanced") == 0) {
    *out = 3;
    return 1;
  }
  return 0;
}

int parseGoal(const char *text, char *out) {
  if (strcmp(text, "loss") == 0 || strcmp(text, "gain") == 0
      || strcmp(text, "endurance") == 0) {
    strcpy(out, text);
    return 1;
  }
  return 0;
}

int intensityCap(int level) {
  if (level == 1) {
    return 2;
  }
  if (level == 2) {
    return 3;
  }
  return 5;
}

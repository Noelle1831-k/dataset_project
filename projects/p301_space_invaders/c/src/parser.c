#include "app.h"

int tokenize(char *line, char tokens[MAX_TOKENS][TOKEN_LEN]) {
  int ntok = 0;
  int i = 0;
  while (line[i] != '\0') {
    while (line[i] == ' ' || line[i] == '\t' || line[i] == '\r' || line[i] == '\n') {
      i += 1;
    }
    if (line[i] == '\0') {
      break;
    }
    int len = 0;
    while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t' && line[i] != '\r' &&
           line[i] != '\n') {
      if (ntok < MAX_TOKENS && len < TOKEN_LEN - 1) {
        tokens[ntok][len] = line[i];
        len += 1;
      }
      i += 1;
    }
    if (ntok < MAX_TOKENS) {
      tokens[ntok][len] = '\0';
      ntok += 1;
    }
  }
  return ntok;
}

int isInt(const char *tok) {
  if (tok == NULL || tok[0] == '\0') {
    return 0;
  }
  int start = 0;
  if (tok[0] == '+' || tok[0] == '-') {
    start = 1;
  }
  int len = (int)strlen(tok) - start;
  if (len <= 0 || len > 9) {
    return 0;
  }
  int i = start;
  while (tok[i] != '\0') {
    if (tok[i] < '0' || tok[i] > '9') {
      return 0;
    }
    i += 1;
  }
  return 1;
}

long long parseIntTok(const char *tok) {
  int start = 0;
  int sign = 1;
  if (tok[0] == '-') {
    sign = -1;
    start = 1;
  } else if (tok[0] == '+') {
    start = 1;
  }
  long long value = 0;
  int i = start;
  while (tok[i] != '\0') {
    value = value * 10 + (tok[i] - '0');
    i += 1;
  }
  return sign * value;
}

int parseIntArg(char tokens[MAX_TOKENS][TOKEN_LEN], int ntok, int idx, long long lo, long long hi,
                long long *out) {
  if (idx < 0 || idx >= ntok) {
    return 0;
  }
  const char *tok = tokens[idx];
  if (!isInt(tok)) {
    return 0;
  }
  long long val = parseIntTok(tok);
  if (val < lo || val > hi) {
    return 0;
  }
  *out = val;
  return 1;
}

int validId(const char *tok) {
  if (tok == NULL || tok[0] == '\0') {
    return 0;
  }
  int len = (int)strlen(tok);
  if (len > 24) {
    return 0;
  }
  int i = 0;
  while (i < len) {
    char ch = tok[i];
    bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
    bool digit = ch >= '0' && ch <= '9';
    if (!alpha && !digit && ch != '_') {
      return 0;
    }
    i += 1;
  }
  return 1;
}

int validKind(const char *tok) {
  if (strcmp(tok, "player") == 0 || strcmp(tok, "alien") == 0) {
    return 1;
  }
  if (strcmp(tok, "boss") == 0) {
    return 1;
  }
  return strcmp(tok, "powerup") == 0;
}

#include "app.h"

/* Tokenizer and strict argument validators for the MealBox protocol. */

bool parse_int_token(const char *tok, long long *out) {
  if (tok == NULL) {
    return false;
  }
  if (tok[0] == '\0') {
    return false;
  }
  size_t index = 0;
  long long sign = 1;
  if (tok[0] == '-') {
    sign = -1;
    index = 1;
  }
  if (tok[index] == '\0') {
    return false;
  }
  long long value = 0;
  while (tok[index] != '\0') {
    char ch = tok[index];
    if (ch < '0' || ch > '9') {
      return false;
    }
    value = value * 10 + (ch - '0');
    if (value > INT_LIMIT) {
      return false;
    }
    index += 1;
  }
  *out = value * sign;
  return true;
}

bool is_valid_name(const char *tok) {
  if (tok == NULL) {
    return false;
  }
  size_t len = strlen(tok);
  if (len < 1 || len > NAME_LIMIT) {
    return false;
  }
  size_t i = 0;
  while (i < len) {
    char ch = tok[i];
    bool digit = ch >= '0' && ch <= '9';
    bool lower = ch >= 'a' && ch <= 'z';
    bool upper = ch >= 'A' && ch <= 'Z';
    if (!(digit || lower || upper || ch == '_' || ch == '-')) {
      return false;
    }
    i += 1;
  }
  return true;
}

bool in_range(long long value, long long low, long long high) {
  if (value < low) {
    return false;
  }
  return value <= high;
}

int split_command(char *line, Tokens *toks) {
  toks->count = 0;
  size_t index = 0;
  while (line[index] != '\0') {
    while (line[index] != '\0' &&
           (line[index] == ' ' || line[index] == '\t' ||
            line[index] == '\r' || line[index] == '\n' ||
            line[index] == '\v' || line[index] == '\f')) {
      index += 1;
    }
    if (line[index] == '\0') {
      break;
    }
    if (toks->count >= MAX_TOKENS) {
      break;
    }
    size_t slot = 0;
    char *target = toks->items[toks->count];
    while (line[index] != '\0' &&
           !(line[index] == ' ' || line[index] == '\t' ||
             line[index] == '\r' || line[index] == '\n' ||
             line[index] == '\v' || line[index] == '\f')) {
      if (slot + 1 < TOKEN_LEN) {
        target[slot] = line[index];
        slot += 1;
      }
      index += 1;
    }
    target[slot] = '\0';
    toks->count += 1;
  }
  if (toks->count > 0) {
    char *head = toks->items[0];
    size_t i = 0;
    while (head[i] != '\0') {
      if (head[i] >= 'a' && head[i] <= 'z') {
        head[i] = (char)(head[i] - 'a' + 'A');
      }
      i += 1;
    }
  }
  return toks->count;
}

bool check_arity(const Tokens *toks, int expected) {
  return toks->count == expected;
}

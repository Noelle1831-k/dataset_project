#include "app.h"

static int is_separator(char ch) {
  return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int split_line(const char *line, char tokens[][TOKEN_MAX], int max_tokens) {
  int count = 0;
  int i = 0;
  while (line[i] != '\0') {
    while (is_separator(line[i])) {
      i += 1;
    }
    if (line[i] == '\0') {
      break;
    }
    int start = i;
    while (line[i] != '\0' && !is_separator(line[i])) {
      i += 1;
    }
    int len = i - start;
    if (count < max_tokens) {
      if (len >= TOKEN_MAX) {
        len = TOKEN_MAX - 1;
      }
      memcpy(tokens[count], line + start, (size_t)len);
      tokens[count][len] = '\0';
      count += 1;
    }
  }
  return count;
}

int parse_int(const char *token, long long lo, long long hi, long long *out) {
  size_t len = strlen(token);
  if (len == 0 || len > 12) {
    return 0;
  }
  size_t pos = 0;
  long long sign = 1;
  if (token[0] == '-' || token[0] == '+') {
    if (token[0] == '-') {
      sign = -1;
    }
    pos = 1;
  }
  if (pos >= len) {
    return 0;
  }
  long long value = 0;
  size_t i = pos;
  for (i = pos; i < len; i += 1) {
    char ch = token[i];
    if (ch < '0' || ch > '9') {
      return 0;
    }
    value = value * 10 + (ch - '0');
  }
  value = sign * value;
  if (value < lo || value > hi) {
    return 0;
  }
  *out = value;
  return 1;
}

int parse_id(const char *token, int *out) {
  long long value = 0;
  if (!parse_int(token, 1, MAX_ID, &value)) {
    return 0;
  }
  *out = (int)value;
  return 1;
}

int parse_word(const char *token, char *out) {
  size_t len = strlen(token);
  if (len == 0 || len > 16) {
    return 0;
  }
  size_t i = 0;
  for (i = 0; i < len; i += 1) {
    if (token[i] == ' ' || token[i] == '\t') {
      return 0;
    }
  }
  memcpy(out, token, len);
  out[len] = '\0';
  return 1;
}

int parse_category(const char *token, char *out) {
  static const char *names[6] = {"city", "landmark", "food", "park", "transit", "hotel"};
  int i = 0;
  for (i = 0; i < 6; i += 1) {
    if (strcmp(token, names[i]) == 0) {
      strcpy(out, names[i]);
      return 1;
    }
  }
  return 0;
}

int parse_mode(const char *token, char *out) {
  static const char *names[4] = {"walk", "bus", "train", "ferry"};
  int i = 0;
  for (i = 0; i < 4; i += 1) {
    if (strcmp(token, names[i]) == 0) {
      strcpy(out, names[i]);
      return 1;
    }
  }
  return 0;
}

int parse_flag(const char *token, int *out) {
  if (strcmp(token, "1") == 0) {
    *out = 1;
    return 1;
  }
  if (strcmp(token, "0") == 0) {
    *out = 0;
    return 1;
  }
  return 0;
}

int parse_phone(const char *token, int *out) {
  long long value = 0;
  if (!parse_int(token, 0, MAX_PHONE, &value)) {
    return 0;
  }
  *out = (int)value;
  return 1;
}

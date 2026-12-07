#include "app.h"

int tokenize_line(const char *line, char tokens[MAX_TOKENS][MAX_TOKEN]) {
  int count = 0;
  int index = 0;
  while (line[index] != '\0') {
    while (line[index] == ' ' || line[index] == '\t' || line[index] == '\n' || line[index] == '\r') {
      index += 1;
    }
    if (line[index] == '\0') {
      break;
    }
    if (count >= MAX_TOKENS) {
      break;
    }
    int length = 0;
    while (line[index] != '\0' && line[index] != ' ' && line[index] != '\t' &&
           line[index] != '\n' && line[index] != '\r') {
      if (length < MAX_TOKEN - 1) {
        tokens[count][length] = line[index];
        length += 1;
      }
      index += 1;
    }
    tokens[count][length] = '\0';
    count += 1;
  }
  return count;
}

int parse_integer(const char *token, long long *out) {
  if (token == NULL || token[0] == '\0') {
    return 0;
  }
  int pos = 0;
  int negative = 0;
  if (token[0] == '-' || token[0] == '+') {
    negative = token[0] == '-';
    pos = 1;
  }
  if (token[pos] == '\0') {
    return 0;
  }
  long long value = 0;
  while (token[pos] != '\0') {
    char ch = token[pos];
    if (ch < '0' || ch > '9') {
      return 0;
    }
    value = value * 10 + (ch - '0');
    if (value > 1000000000000LL) {
      return 0;
    }
    pos += 1;
  }
  if (negative) {
    value = -value;
  }
  *out = value;
  return 1;
}

int parse_uint(const char *token, long long low, long long high, long long *out) {
  long long value = 0;
  if (!parse_integer(token, &value)) {
    return 0;
  }
  if (value < low || value > high) {
    return 0;
  }
  *out = value;
  return 1;
}

void upper_copy(char *dst, const char *src, int cap) {
  int i = 0;
  while (src[i] != '\0' && i < cap - 1) {
    char ch = src[i];
    if (ch >= 'a' && ch <= 'z') {
      ch = (char)(ch - 'a' + 'A');
    }
    dst[i] = ch;
    i += 1;
  }
  dst[i] = '\0';
}

int kind_from_token(const char *token) {
  char upper[MAX_TOKEN];
  upper_copy(upper, token, MAX_TOKEN);
  if (strcmp(upper, "HOUSE") == 0) {
    return KIND_HOUSE;
  }
  if (strcmp(upper, "TEMPLE") == 0) {
    return KIND_TEMPLE;
  }
  if (strcmp(upper, "MARKET") == 0) {
    return KIND_MARKET;
  }
  return -1;
}

const char *kind_name(int kind) {
  if (kind == KIND_HOUSE) {
    return "HOUSE";
  }
  if (kind == KIND_TEMPLE) {
    return "TEMPLE";
  }
  if (kind == KIND_MARKET) {
    return "MARKET";
  }
  return "UNKNOWN";
}

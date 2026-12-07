#include "app.h"

int tokenize(const char *line, char tokens[MAX_TOKENS][MAX_TOKEN]) {
  int count = 0;
  size_t index = 0;
  while (line[index] != '\0') {
    while (line[index] != '\0' && isspace((unsigned char)line[index])) {
      index += 1;
    }
    size_t start = index;
    while (line[index] != '\0' && !isspace((unsigned char)line[index])) {
      index += 1;
    }
    if (index > start && count < MAX_TOKENS) {
      size_t length = index - start;
      if (length >= MAX_TOKEN) {
        length = MAX_TOKEN - 1;
      }
      memcpy(tokens[count], line + start, length);
      tokens[count][length] = '\0';
      count += 1;
    }
  }
  return count;
}

bool parse_integer(const char *text, long long *out) {
  if (text == NULL || text[0] == '\0') {
    return false;
  }
  size_t index = 0;
  long long sign = 1;
  if (text[0] == '+' || text[0] == '-') {
    if (text[1] == '\0') {
      return false;
    }
    sign = text[0] == '-' ? -1 : 1;
    index = 1;
  }
  long long total = 0;
  while (text[index] != '\0') {
    char ch = text[index];
    if (ch < '0' || ch > '9') {
      return false;
    }
    total = total * 10 + (ch - '0');
    if (total > 10000000000LL) {
      return false;
    }
    index += 1;
  }
  *out = sign * total;
  return true;
}

bool parse_kind(const char *text, char *out) {
  if (text == NULL) {
    return false;
  }
  if (strcmp(text, "module") == 0 || strcmp(text, "class") == 0 ||
      strcmp(text, "function") == 0) {
    strcpy(out, text);
    return true;
  }
  return false;
}

bool is_name(const char *text) {
  if (text == NULL) {
    return false;
  }
  size_t length = strlen(text);
  if (length < 1 || length > 32) {
    return false;
  }
  for (size_t index = 0; index < length; index += 1) {
    char ch = text[index];
    bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
    bool digit = ch >= '0' && ch <= '9';
    bool extra = ch == '_' || ch == '.' || ch == '-';
    if (!letter && !digit && !extra) {
      return false;
    }
  }
  return true;
}

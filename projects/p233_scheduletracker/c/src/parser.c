#include "app.h"

char g_error[12] = "E_ARG";

void set_error(const char *code) {
  size_t length = strlen(code);
  if (length > 11) {
    length = 11;
  }
  memcpy(g_error, code, length);
  g_error[length] = '\0';
}

int tokenize_line(char *line, char **tokens, int max_tokens) {
  int count = 0;
  char *cursor = line;
  while (*cursor != '\0' && *cursor != '\n' && *cursor != '\r') {
    while (*cursor == ' ' || *cursor == '\t') {
      cursor += 1;
    }
    if (*cursor == '\0' || *cursor == '\n' || *cursor == '\r') {
      break;
    }
    if (count >= max_tokens) {
      break;
    }
    tokens[count] = cursor;
    count += 1;
    while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t'
           && *cursor != '\n' && *cursor != '\r') {
      cursor += 1;
    }
    if (*cursor == '\0') {
      break;
    }
    *cursor = '\0';
    cursor += 1;
  }
  return count;
}

int is_int_token(const char *text) {
  size_t pos = 0;
  size_t length = strlen(text);
  if (length == 0) {
    return 0;
  }
  if (text[0] == '+' || text[0] == '-') {
    pos = 1;
  }
  if (pos >= length) {
    return 0;
  }
  while (pos < length) {
    char ch = text[pos];
    if (ch < '0' || ch > '9') {
      return 0;
    }
    pos += 1;
  }
  return 1;
}

long long parse_integer(const char *text, int *ok) {
  if (!is_int_token(text)) {
    set_error("E_ARG");
    *ok = 0;
    return 0;
  }
  int negative = text[0] == '-';
  size_t pos = 0;
  if (text[0] == '+' || text[0] == '-') {
    pos = 1;
  }
  long long value = 0;
  while (text[pos] != '\0') {
    int digit = text[pos] - '0';
    if (value > 400000000000000000LL) {
      value = 400000000000000000LL;
    } else {
      value = value * 10 + digit;
    }
    pos += 1;
  }
  *ok = 1;
  return negative ? -value : value;
}

int valid_id(const char *text) {
  size_t length = strlen(text);
  size_t i = 0;
  if (length == 0 || length > MAX_ID) {
    return 0;
  }
  while (i < length) {
    char ch = text[i];
    int letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
    int digit = ch >= '0' && ch <= '9';
    int extra = ch == '_' || ch == '-';
    if (!letter && !digit && !extra) {
      return 0;
    }
    i += 1;
  }
  return 1;
}

int valid_title(const char *text) {
  size_t length = strlen(text);
  size_t i = 0;
  if (length == 0 || length > MAX_TITLE) {
    return 0;
  }
  while (i < length) {
    char ch = text[i];
    int letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
    int digit = ch >= '0' && ch <= '9';
    int extra = ch == '_' || ch == '-' || ch == '.';
    if (!letter && !digit && !extra) {
      return 0;
    }
    i += 1;
  }
  return 1;
}

void upper_copy(const char *src, char *dst) {
  size_t i = 0;
  while (src[i] != '\0' && i < MAX_TITLE + 1) {
    char ch = src[i];
    if (ch >= 'a' && ch <= 'z') {
      dst[i] = (char)(ch - 'a' + 'A');
    } else {
      dst[i] = ch;
    }
    i += 1;
  }
  dst[i] = '\0';
}

int check_day(long long value) {
  if (value < 0 || value > MAX_DAY) {
    set_error("E_DOMAIN");
    return 0;
  }
  return 1;
}

int check_span(long long start, long long dur) {
  if (start < 0 || start > MAX_END || dur < 1 || dur > MAX_DUR) {
    set_error("E_DOMAIN");
    return 0;
  }
  if (start + dur > MAX_END) {
    set_error("E_DOMAIN");
    return 0;
  }
  return 1;
}

int check_prio(long long value) {
  if (value < 1 || value > MAX_PRIO) {
    set_error("E_DOMAIN");
    return 0;
  }
  return 1;
}

int parse_status(const char *text, int *ok) {
  if (strcmp(text, "OPEN") == 0) {
    *ok = 1;
    return 0;
  }
  if (strcmp(text, "DONE") == 0) {
    *ok = 1;
    return 1;
  }
  set_error("E_ARG");
  *ok = 0;
  return 0;
}

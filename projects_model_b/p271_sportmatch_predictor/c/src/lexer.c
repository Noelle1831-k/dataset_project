#include "common.h"

static const char *const SPORTS[] = {"SOCCER", "BASKETBALL", "TENNIS", "HOCKEY", "BASEBALL"};
static const size_t SPORT_COUNT = sizeof(SPORTS) / sizeof(SPORTS[0]);

static bool is_id_char(char ch) {
  if (ch >= 'a' && ch <= 'z') {
    return true;
  }
  if (ch >= 'A' && ch <= 'Z') {
    return true;
  }
  if (ch >= '0' && ch <= '9') {
    return true;
  }
  return ch == '-' || ch == '_';
}

bool lex_tokenize(const char *line, Command *command) {
  size_t pos = 0;
  int index = 0;

  command->count = 0;
  command->verb[0] = '\0';
  for (int i = 0; i < ARG_CAP; ++i) {
    command->args[i][0] = '\0';
  }
  while (line[pos] != '\0') {
    while (line[pos] != '\0' && isspace((unsigned char)line[pos])) {
      pos += 1;
    }
    if (line[pos] == '\0') {
      break;
    }
    size_t length = 0;
    size_t capacity = 0;
    char *dest = NULL;
    if (index == 0) {
      dest = command->verb;
      capacity = VERB_CAP;
    } else if (index <= ARG_CAP) {
      dest = command->args[index - 1];
      capacity = TOKEN_CAP;
    }
    while (line[pos] != '\0' && !isspace((unsigned char)line[pos])) {
      if (dest != NULL && length + 1 < capacity) {
        dest[length] = line[pos];
        length += 1;
      }
      pos += 1;
    }
    if (dest != NULL) {
      dest[length] = '\0';
    }
    index += 1;
  }
  if (index == 0) {
    return false;
  }
  command->count = index - 1;
  for (size_t i = 0; command->verb[i] != '\0'; ++i) {
    command->verb[i] = (char)toupper((unsigned char)command->verb[i]);
  }
  return true;
}

bool lex_parse_int(const char *token, int64_t *out) {
  size_t length = strlen(token);
  size_t start = 0;
  bool negative = false;
  int64_t value = 0;

  if (length == 0) {
    return false;
  }
  if (token[0] == '+' || token[0] == '-') {
    negative = token[0] == '-';
    start = 1;
  }
  if (length - start == 0 || length - start > 9) {
    return false;
  }
  for (size_t i = start; i < length; ++i) {
    if (!isdigit((unsigned char)token[i])) {
      return false;
    }
    value = value * 10 + (token[i] - '0');
  }
  *out = negative ? -value : value;
  return true;
}

bool lex_bounded_int(const char *token, int64_t low, int64_t high, int64_t *out, const char **code) {
  int64_t value = 0;

  if (!lex_parse_int(token, &value)) {
    *code = "SYNTAX";
    return false;
  }
  if (value < low || value > high) {
    *code = "BAD_NUMBER";
    return false;
  }
  *out = value;
  return true;
}

bool lex_valid_id(const char *token) {
  size_t length = strlen(token);

  if (length == 0 || length > 32) {
    return false;
  }
  for (size_t i = 0; i < length; ++i) {
    if (!is_id_char(token[i])) {
      return false;
    }
  }
  return true;
}

bool lex_valid_team(const char *token) {
  size_t length = strlen(token);

  if (length == 0 || length > 24) {
    return false;
  }
  for (size_t i = 0; i < length; ++i) {
    if (!is_id_char(token[i]) && token[i] != '.') {
      return false;
    }
  }
  return true;
}

bool lex_decode_sport(const char *token, char *sport, size_t cap) {
  char upper[SPORT_CAP];

  if (strlen(token) == 0 || strlen(token) >= cap) {
    return false;
  }
  for (size_t i = 0; token[i] != '\0' && i + 1 < cap; ++i) {
    upper[i] = (char)toupper((unsigned char)token[i]);
    upper[i + 1] = '\0';
  }
  for (size_t i = 0; i < SPORT_COUNT; ++i) {
    if (strcmp(upper, SPORTS[i]) == 0) {
      strcpy(sport, upper);
      return true;
    }
  }
  return false;
}

bool lex_arity_ok(const Command *command, int expected) {
  return command->count == expected;
}

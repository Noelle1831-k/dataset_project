#include "common.h"

const char *lex_parse(const char *line, Tokens *tokens) {
  char work[512];
  size_t length = strlen(line);
  if (length >= sizeof(work)) return "SYNTAX";
  memcpy(work, line, length + 1);
  tokens->n = 0;
  tokens->cmd[0] = '\0';
  char *token = strtok(work, " \t\r\n");
  if (token == NULL) return NULL;
  if (strlen(token) >= sizeof(tokens->cmd)) return "SYNTAX";
  for (size_t i = 0; token[i] != '\0'; ++i) tokens->cmd[i] = (char)toupper((unsigned char)token[i]);
  tokens->cmd[strlen(token)] = '\0';
  while ((token = strtok(NULL, " \t\r\n")) != NULL) {
    if (tokens->n >= MAX_TOKENS) return "SYNTAX";
    char *eq = strchr(token, '=');
    if (eq == NULL || eq == token || eq[1] == '\0') return "SYNTAX";
    *eq = '\0';
    const char *key = token;
    const char *value = eq + 1;
    if (strlen(key) >= sizeof(tokens->keys[0]) || strlen(value) >= sizeof(tokens->vals[0])) return "SYNTAX";
    for (int i = 0; i < tokens->n; ++i) if (strcmp(tokens->keys[i], key) == 0) return "SYNTAX";
    strcpy(tokens->keys[tokens->n], key);
    strcpy(tokens->vals[tokens->n], value);
    tokens->n += 1;
  }
  return NULL;
}

const char *lex_get(const Tokens *tokens, const char *key) {
  for (int i = 0; i < tokens->n; ++i) if (strcmp(tokens->keys[i], key) == 0) return tokens->vals[i];
  return NULL;
}

const char *lex_int(const char *text, int64_t low, int64_t high, int64_t *out) {
  size_t pos = (text[0] == '-') ? 1 : 0;
  if (text[pos] == '\0') return "RANGE";
  for (size_t i = pos; text[i] != '\0'; ++i) if (!isdigit((unsigned char)text[i])) return "RANGE";
  int64_t value = 0;
  for (size_t i = pos; text[i] != '\0'; ++i) {
    int digit = text[i] - '0';
    if (value > (INT64_MAX - digit) / 10) return "RANGE";
    value = value * 10 + digit;
  }
  if (pos == 1) value = -value;
  if (value < low || value > high) return "RANGE";
  *out = value;
  return NULL;
}

const char *lex_id(const char *text, char *out) {
  size_t length = strlen(text);
  if (length == 0 || length >= 17) return "ID";
  for (size_t i = 0; i < length; ++i) {
    if (!isalnum((unsigned char)text[i]) && text[i] != '_' && text[i] != '-') return "ID";
  }
  strcpy(out, text);
  return NULL;
}

const char *lex_kind(const char *text, char *out) {
  if (strcmp(text, "hotel") != 0 && strcmp(text, "restaurant") != 0 && strcmp(text, "sport") != 0 && strcmp(text, "spa") != 0) return "KIND";
  strcpy(out, text);
  return NULL;
}

const char *lex_only(const Tokens *tokens, const char *const *allowed, int count) {
  for (int i = 0; i < tokens->n; ++i) {
    bool found = false;
    for (int j = 0; j < count; ++j) if (strcmp(tokens->keys[i], allowed[j]) == 0) found = true;
    if (!found) return "ARG";
  }
  return NULL;
}

const char *lex_require(const Tokens *tokens, const char *const *keys, int count) {
  for (int i = 0; i < count; ++i) if (lex_get(tokens, keys[i]) == NULL) return "MISSING";
  return NULL;
}

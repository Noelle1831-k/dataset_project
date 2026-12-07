#include "common.h"

const char *status_name(StatusCode status) {
  switch (status) {
    case ST_OK: return "OK";
    case ST_SYNTAX: return "SYNTAX";
    case ST_BAD_ARG: return "BAD_ARG";
    case ST_BOUNDS: return "BOUNDS";
    case ST_DUPLICATE: return "DUPLICATE";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_EMPTY: return "EMPTY";
    case ST_CONFLICT: return "CONFLICT";
    case ST_LIMIT: return "LIMIT";
  }
  return "BAD_ARG";
}

static bool valid_key(const char *key, size_t length) {
  if (length == 0 || length > MAX_KEY || key[0] < 'a' || key[0] > 'z') return false;
  for (size_t i = 0; i < length; ++i) {
    char ch = key[i];
    bool okay = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
    if (!okay) return false;
  }
  return true;
}

StatusCode lex_tokenize(const char *line, ParsedLine *parsed, bool *present) {
  char buffer[MAX_LINE + 1];
  size_t length = strlen(line);
  if (length > MAX_LINE) length = MAX_LINE;
  memcpy(buffer, line, length);
  buffer[length] = '\0';
  char *start = buffer;
  while (*start != '\0' && isspace((unsigned char)*start)) ++start;
  if (*start == '\0') {
    *present = false;
    return ST_OK;
  }
  char *end = buffer + strlen(buffer) - 1;
  while (end > start && isspace((unsigned char)*end)) --end;
  end[1] = '\0';
  *present = true;
  parsed->tokens.count = 0;
  char *cursor = start;
  char *word_end = cursor;
  while (*word_end != '\0' && !isspace((unsigned char)*word_end)) ++word_end;
  size_t command_length = (size_t)(word_end - cursor);
  if (command_length > MAX_COMMAND) return ST_SYNTAX;
  for (size_t i = 0; i < command_length; ++i) {
    parsed->command[i] = (char)toupper((unsigned char)cursor[i]);
  }
  parsed->command[command_length] = '\0';
  cursor = word_end;
  while (*cursor != '\0') {
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) ++cursor;
    if (*cursor == '\0') break;
    char *token_end = cursor;
    while (*token_end != '\0' && !isspace((unsigned char)*token_end)) ++token_end;
    char *equals = strchr(cursor, '=');
    if (equals == NULL || equals >= token_end) return ST_SYNTAX;
    size_t key_length = (size_t)(equals - cursor);
    size_t value_length = (size_t)(token_end - equals - 1);
    if (!valid_key(cursor, key_length) || value_length == 0) return ST_BAD_ARG;
    for (int i = 0; i < parsed->tokens.count; ++i) {
      if (strncmp(parsed->tokens.items[i].key, cursor, key_length) == 0 &&
          parsed->tokens.items[i].key[key_length] == '\0') {
        return ST_DUPLICATE;
      }
    }
    if (value_length > MAX_TEXT) return ST_BOUNDS;
    if (parsed->tokens.count >= MAX_TOKENS) return ST_LIMIT;
    Token *token = &parsed->tokens.items[parsed->tokens.count++];
    memcpy(token->key, cursor, key_length);
    token->key[key_length] = '\0';
    memcpy(token->value, equals + 1, value_length);
    token->value[value_length] = '\0';
    cursor = token_end;
  }
  return ST_OK;
}

StatusCode lex_parse_int(const char *value, int64_t low, int64_t high, int64_t *out) {
  if (*value == '\0') return ST_BAD_ARG;
  int64_t number = 0;
  bool too_big = false;
  for (const char *cursor = value; *cursor != '\0'; ++cursor) {
    if (*cursor < '0' || *cursor > '9') return ST_BAD_ARG;
    if (!too_big) {
      number = number * 10 + (*cursor - '0');
      if (number > high) too_big = true;
    }
  }
  if (too_big || number < low) return ST_BOUNDS;
  *out = number;
  return ST_OK;
}

StatusCode lex_parse_text(const char *value, char *out) {
  size_t length = strlen(value);
  if (length == 0 || length > MAX_TEXT) return ST_BOUNDS;
  for (size_t i = 0; i < length; ++i) {
    char ch = value[i];
    bool okay = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
    if (!okay) return ST_BAD_ARG;
  }
  memcpy(out, value, length + 1);
  return ST_OK;
}

int lex_choice_index(const char *value, const char *const *choices, int count) {
  for (int i = 0; i < count; ++i) {
    if (strcmp(value, choices[i]) == 0) return i;
  }
  return -1;
}

const char *lex_get(const TokenMap *tokens, const char *key) {
  for (int i = 0; i < tokens->count; ++i) {
    if (strcmp(tokens->items[i].key, key) == 0) return tokens->items[i].value;
  }
  return NULL;
}

bool lex_has(const TokenMap *tokens, const char *key) { return lex_get(tokens, key) != NULL; }

StatusCode lex_only(const TokenMap *tokens, const char *const *allowed, int count) {
  for (int i = 0; i < tokens->count; ++i) {
    bool found = false;
    for (int j = 0; j < count; ++j) {
      if (strcmp(tokens->items[i].key, allowed[j]) == 0) {
        found = true;
        break;
      }
    }
    if (!found) return ST_BAD_ARG;
  }
  return ST_OK;
}

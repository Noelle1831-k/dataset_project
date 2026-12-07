#include "common.h"

const char *ng_status_text(StatusCode status) {
  switch (status) {
    case ST_OK: return "OK";
    case ST_SYNTAX: return "SYNTAX";
    case ST_BAD_ARG: return "BAD_ARG";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_EXISTS: return "EXISTS";
    case ST_EMPTY: return "EMPTY";
    case ST_UNKNOWN_CMD: return "UNKNOWN_CMD";
  }
  return "INTERNAL";
}

static void lex_trim(char *text) {
  size_t length = strlen(text);
  size_t start = 0;
  while (start < length && isspace((unsigned char)text[start])) {
    start++;
  }
  while (length > start && isspace((unsigned char)text[length - 1])) {
    length--;
  }
  size_t width = length - start;
  if (start > 0) {
    memmove(text, text + start, width);
  }
  text[width] = '\0';
}

StatusCode lex_parse_line(const char *line, LexedLine *out, bool *present) {
  char text[NG_LINE_MAX];
  *present = false;
  out->arg_count = 0;
  if (strlen(line) >= sizeof(text)) {
    return ST_SYNTAX;
  }
  strcpy(text, line);
  lex_trim(text);
  if (text[0] == '\0') {
    return ST_OK;
  }
  char *token = NULL;
  int count = 0;
  for (token = strtok(text, " \t\r\n"); token != NULL;
       token = strtok(NULL, " \t\r\n")) {
    if (count == 0) {
      size_t length = strlen(token);
      if (length == 0 || length >= sizeof(out->command)) {
        return ST_SYNTAX;
      }
      for (size_t index = 0; index < length; index++) {
        char ch = (char)toupper((unsigned char)token[index]);
        if (ch < 'A' || ch > 'Z') {
          return ST_SYNTAX;
        }
        out->command[index] = ch;
      }
      out->command[length] = '\0';
    } else {
      if (out->arg_count >= NG_MAX_ARGS) {
        return ST_SYNTAX;
      }
      char *equals = strchr(token, '=');
      if (equals == NULL || strchr(equals + 1, '=') != NULL) {
        return ST_SYNTAX;
      }
      *equals = '\0';
      const char *key = token;
      const char *value = equals + 1;
      if (*key == '\0' || *value == '\0' || strlen(key) >= sizeof(NamedArg)) {
        return ST_SYNTAX;
      }
      NamedArg *slot = &out->args[out->arg_count];
      size_t key_length = strlen(key);
      for (size_t index = 0; index < key_length; index++) {
        char ch = key[index];
        if ((ch < 'a' || ch > 'z') && ch != '_') {
          return ST_SYNTAX;
        }
        slot->key[index] = ch;
      }
      slot->key[key_length] = '\0';
      if (strlen(value) >= sizeof(slot->value)) {
        return ST_SYNTAX;
      }
      strcpy(slot->value, value);
      for (int prior = 0; prior < out->arg_count; prior++) {
        if (strcmp(out->args[prior].key, slot->key) == 0) {
          return ST_SYNTAX;
        }
      }
      out->arg_count++;
    }
    count++;
  }
  *present = true;
  return ST_OK;
}

bool lex_has_arg(const LexedLine *line, const char *key) {
  for (int index = 0; index < line->arg_count; index++) {
    if (strcmp(line->args[index].key, key) == 0) {
      return true;
    }
  }
  return false;
}

const char *lex_arg_value(const LexedLine *line, const char *key) {
  for (int index = 0; index < line->arg_count; index++) {
    if (strcmp(line->args[index].key, key) == 0) {
      return line->args[index].value;
    }
  }
  return NULL;
}

StatusCode lex_require_args(const LexedLine *line, const char *const allowed[],
                            const char *const required[]) {
  for (int index = 0; index < line->arg_count; index++) {
    bool found = false;
    for (int item = 0; allowed[item] != NULL; item++) {
      if (strcmp(line->args[index].key, allowed[item]) == 0) {
        found = true;
        break;
      }
    }
    if (!found) {
      return ST_SYNTAX;
    }
  }
  for (int item = 0; required[item] != NULL; item++) {
    if (!lex_has_arg(line, required[item])) {
      return ST_SYNTAX;
    }
  }
  return ST_OK;
}

int lex_read_int(const LexedLine *line, const char *key, bool has_default,
                 int default_value, int low, int high, StatusCode *status) {
  const char *text = lex_arg_value(line, key);
  if (text == NULL) {
    if (!has_default) {
      *status = ST_SYNTAX;
      return 0;
    }
    *status = ST_OK;
    return default_value;
  }
  size_t start = 0;
  if (text[0] == '+' || text[0] == '-') {
    start = 1;
  }
  if (text[start] == '\0') {
    *status = ST_BAD_ARG;
    return 0;
  }
  int64_t value = 0;
  for (size_t index = start; text[index] != '\0'; index++) {
    if (text[index] < '0' || text[index] > '9') {
      *status = ST_BAD_ARG;
      return 0;
    }
    value = value * 10 + (text[index] - '0');
    if (value > 1000000000LL) {
      *status = ST_BAD_ARG;
      return 0;
    }
  }
  if (text[0] == '-') {
    value = -value;
  }
  if (value < low || value > high) {
    *status = ST_BAD_ARG;
    return 0;
  }
  *status = ST_OK;
  return (int)value;
}

const char *lex_read_enum(const LexedLine *line, const char *key,
                          const char *const choices[], int choice_count,
                          const char *default_value, StatusCode *status) {
  static char buffer[64];
  const char *text = lex_arg_value(line, key);
  if (text == NULL) {
    if (default_value == NULL) {
      *status = ST_SYNTAX;
      return NULL;
    }
    *status = ST_OK;
    return default_value;
  }
  size_t length = strlen(text);
  if (length >= sizeof(buffer)) {
    *status = ST_BAD_ARG;
    return NULL;
  }
  for (size_t index = 0; index <= length; index++) {
    buffer[index] = (char)tolower((unsigned char)text[index]);
  }
  for (int index = 0; index < choice_count; index++) {
    if (strcmp(buffer, choices[index]) == 0) {
      *status = ST_OK;
      return choices[index];
    }
  }
  *status = ST_BAD_ARG;
  return NULL;
}

const char *lex_read_id(const LexedLine *line, const char *key, bool required,
                        StatusCode *status) {
  const char *text = lex_arg_value(line, key);
  if (text == NULL) {
    *status = required ? ST_SYNTAX : ST_OK;
    return NULL;
  }
  if (!dom_is_identifier(text)) {
    *status = ST_BAD_ARG;
    return NULL;
  }
  *status = ST_OK;
  return text;
}

const char *lex_read_label(const LexedLine *line, const char *key, bool required,
                           StatusCode *status) {
  const char *text = lex_arg_value(line, key);
  if (text == NULL) {
    *status = required ? ST_SYNTAX : ST_OK;
    return NULL;
  }
  if (!dom_is_label(text)) {
    *status = ST_BAD_ARG;
    return NULL;
  }
  *status = ST_OK;
  return text;
}

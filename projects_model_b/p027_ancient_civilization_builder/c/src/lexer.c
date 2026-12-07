#include "common.h"

static bool lex_alpha(char ch) {
  return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

StatusCode lex_tokenize(const char *line, char (*tokens)[MAX_TOKEN_LEN], int *count) {
  size_t i = 0;
  size_t length = strlen(line);
  int n = 0;
  while (i < length) {
    while (i < length && isspace((unsigned char)line[i])) {
      i++;
    }
    size_t start = i;
    while (i < length && !isspace((unsigned char)line[i])) {
      i++;
    }
    if (i > start) {
      size_t token_len = i - start;
      if (n >= MAX_TOKENS || token_len >= MAX_TOKEN_LEN) {
        return ST_SYNTAX;
      }
      memcpy(tokens[n], line + start, token_len);
      tokens[n][token_len] = '\0';
      n++;
    }
  }
  *count = n;
  return ST_OK;
}

StatusCode lex_parse_int(const char *text, int64_t lo, int64_t hi, int64_t *out) {
  size_t length = strlen(text);
  if (length == 0 || length > 12) {
    return ST_TYPE;
  }
  int64_t value = 0;
  for (size_t i = 0; i < length; i++) {
    char ch = text[i];
    if (ch < '0' || ch > '9') {
      return ST_TYPE;
    }
    value = value * 10 + (int64_t)(ch - '0');
  }
  if (value < lo || value > hi) {
    return ST_RANGE;
  }
  *out = value;
  return ST_OK;
}

StatusCode lex_parse_ident(const char *text, char *out, size_t cap) {
  size_t length = strlen(text);
  if (length == 0 || length > MAX_ID_LEN || text[0] < 'a' || text[0] > 'z') {
    return ST_BAD_ARG;
  }
  for (size_t i = 0; i < length; i++) {
    char ch = text[i];
    bool lower = ch >= 'a' && ch <= 'z';
    bool digit = ch >= '0' && ch <= '9';
    if (!lower && !digit && ch != '_') {
      return ST_BAD_ARG;
    }
  }
  if (length + 1 > cap) {
    return ST_BAD_ARG;
  }
  memcpy(out, text, length + 1);
  return ST_OK;
}

bool lex_has_field(const ParsedLine *line, const char *key) {
  for (int i = 0; i < line->nfields; i++) {
    if (strcmp(line->fields[i].key, key) == 0) {
      return true;
    }
  }
  return false;
}

const char *lex_field(const ParsedLine *line, const char *key) {
  for (int i = 0; i < line->nfields; i++) {
    if (strcmp(line->fields[i].key, key) == 0) {
      return line->fields[i].value;
    }
  }
  return NULL;
}

StatusCode lex_parse_line(const char *line, const char *const *allowed, int nallowed,
                          const char *const *required, int nrequired, ParsedLine *out) {
  char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
  int ntok = 0;
  StatusCode status = lex_tokenize(line, tokens, &ntok);
  if (status != ST_OK) {
    return status;
  }
  if (ntok == 0) {
    return ST_SYNTAX;
  }
  if (strchr(tokens[0], '=') != NULL || strlen(tokens[0]) > 8) {
    return ST_SYNTAX;
  }
  for (size_t i = 0; tokens[0][i] != '\0'; i++) {
    if (!lex_alpha(tokens[0][i])) {
      return ST_SYNTAX;
    }
  }
  memset(out, 0, sizeof(*out));
  size_t verb_len = strlen(tokens[0]);
  if (verb_len >= sizeof(out->verb)) {
    return ST_SYNTAX;
  }
  for (size_t i = 0; i <= verb_len; i++) {
    char ch = tokens[0][i];
    if (ch >= 'a' && ch <= 'z') {
      ch = (char)(ch - 32);
    }
    out->verb[i] = ch;
  }
  for (int i = 1; i < ntok; i++) {
    const char *eq = strchr(tokens[i], '=');
    if (eq == NULL || eq == tokens[i] || eq[1] == '\0') {
      return ST_SYNTAX;
    }
    size_t key_len = (size_t)(eq - tokens[i]);
    size_t value_len = strlen(eq + 1);
    if (key_len >= 24 || value_len >= 48 || out->nfields >= MAX_FIELDS) {
      return ST_SYNTAX;
    }
    Field *field = &out->fields[out->nfields];
    memcpy(field->key, tokens[i], key_len);
    field->key[key_len] = '\0';
    memcpy(field->value, eq + 1, value_len + 1);
    for (int j = 0; j < out->nfields; j++) {
      if (strcmp(out->fields[j].key, field->key) == 0) {
        return ST_SYNTAX;
      }
    }
    out->nfields++;
  }
  for (int i = 0; i < out->nfields; i++) {
    bool known = false;
    for (int j = 0; j < nallowed; j++) {
      if (strcmp(out->fields[i].key, allowed[j]) == 0) {
        known = true;
        break;
      }
    }
    if (!known) {
      return ST_SYNTAX;
    }
  }
  for (int i = 0; i < nrequired; i++) {
    if (!lex_has_field(out, required[i])) {
      return ST_BAD_ARG;
    }
  }
  return ST_OK;
}

StatusCode lex_require_choice(const char *value, const char *const *choices, int nchoices) {
  for (int i = 0; i < nchoices; i++) {
    if (strcmp(value, choices[i]) == 0) {
      return ST_OK;
    }
  }
  return ST_BAD_ARG;
}

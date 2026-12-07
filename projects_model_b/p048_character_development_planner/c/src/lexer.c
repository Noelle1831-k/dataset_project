#include "common.h"

static void lex_upper(char *text)
{
  size_t index = 0;
  while (text[index] != '\0') {
    text[index] = (char)toupper((unsigned char)text[index]);
    index++;
  }
}

static void lex_lower(char *text)
{
  size_t index = 0;
  while (text[index] != '\0') {
    text[index] = (char)tolower((unsigned char)text[index]);
    index++;
  }
}

const char *lex_split(const char *line, char *head, char tokens[][LEX_TOKEN_MAX],
                      int *count)
{
  char words[LEX_MAX_TOKENS][LEX_TOKEN_MAX];
  int found = 0;
  const char *cursor = line;
  while (*cursor != '\0') {
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
      cursor++;
    }
    if (*cursor == '\0') {
      break;
    }
    size_t length = 0;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
      if (length + 1 >= LEX_TOKEN_MAX) {
        return "SYNTAX";
      }
      words[found][length] = *cursor;
      length++;
      cursor++;
    }
    words[found][length] = '\0';
    found++;
    if (found > LEX_MAX_FIELDS + 1) {
      return "SYNTAX";
    }
  }
  if (found == 0) {
    return "SYNTAX";
  }
  if (strlen(words[0]) + 1 > LEX_WORD_MAX) {
    return "SYNTAX";
  }
  memcpy(head, words[0], strlen(words[0]) + 1);
  lex_upper(head);
  for (int index = 1; index < found; index++) {
    memcpy(tokens[index - 1], words[index], strlen(words[index]) + 1);
  }
  *count = found - 1;
  return NULL;
}

const char *lex_fields(const char tokens[][LEX_TOKEN_MAX], int count,
                       LexFields *out)
{
  out->count = 0;
  if (count > LEX_MAX_FIELDS) {
    return "SYNTAX";
  }
  for (int index = 0; index < count; index++) {
    const char *token = tokens[index];
    const char *eq = strchr(token, '=');
    if (eq == NULL || eq == token || eq[1] == '\0') {
      return "SYNTAX";
    }
    if (strchr(eq + 1, '=') != NULL) {
      return "SYNTAX";
    }
    size_t key_len = (size_t)(eq - token);
    size_t value_len = strlen(eq + 1);
    if (key_len + 1 >= LEX_WORD_MAX) {
      return "SYNTAX";
    }
    LexPair *pair = &out->pairs[out->count];
    memcpy(pair->key, token, key_len);
    pair->key[key_len] = '\0';
    lex_upper(pair->key);
    if (value_len + 1 >= LEX_TOKEN_MAX) {
      return "SYNTAX";
    }
    memcpy(pair->value, eq + 1, value_len + 1);
    for (int prior = 0; prior < out->count; prior++) {
      if (strcmp(out->pairs[prior].key, pair->key) == 0) {
        return "SYNTAX";
      }
    }
    out->count++;
  }
  return NULL;
}

const char *lex_text(const LexFields *fields, const char *key)
{
  for (int index = 0; index < fields->count; index++) {
    if (strcmp(fields->pairs[index].key, key) == 0) {
      return fields->pairs[index].value;
    }
  }
  return NULL;
}

const char *lex_require(const LexFields *fields, const char *const *allowed,
                        int allowed_count)
{
  for (int index = 0; index < fields->count; index++) {
    int found = 0;
    for (int slot = 0; slot < allowed_count; slot++) {
      if (strcmp(fields->pairs[index].key, allowed[slot]) == 0) {
        found = 1;
        break;
      }
    }
    if (!found) {
      return "SYNTAX";
    }
  }
  return NULL;
}

static bool lex_scan_int(const char *raw, int64_t *out)
{
  bool negative = raw[0] == '-';
  size_t start = negative ? 1 : 0;
  size_t length = strlen(raw);
  if (length <= start || length - start > 12) {
    return false;
  }
  int64_t total = 0;
  for (size_t index = start; index < length; index++) {
    char ch = raw[index];
    if (ch < '0' || ch > '9') {
      return false;
    }
    total = total * 10 + (int64_t)(ch - '0');
  }
  *out = negative ? -total : total;
  return true;
}

const char *lex_int(const LexFields *fields, const char *key, int64_t low,
                    int64_t high, bool required, int64_t fallback, int64_t *out)
{
  const char *raw = lex_text(fields, key);
  if (raw == NULL) {
    if (!required) {
      *out = fallback;
      return NULL;
    }
    return "ARG_MISSING";
  }
  int64_t value = 0;
  if (!lex_scan_int(raw, &value)) {
    return "BAD_INT";
  }
  if (value < low || value > high) {
    return "RANGE";
  }
  *out = value;
  return NULL;
}

const char *lex_word(const LexFields *fields, const char *key, size_t low,
                     size_t high, char *out, size_t cap)
{
  const char *raw = lex_text(fields, key);
  if (raw == NULL) {
    return "ARG_MISSING";
  }
  size_t length = strlen(raw);
  if (length < low || length > high || length + 1 > cap) {
    return "BAD_TEXT";
  }
  for (size_t index = 0; index < length; index++) {
    char ch = raw[index];
    bool safe = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
    if (!safe) {
      return "BAD_TEXT";
    }
  }
  memcpy(out, raw, length + 1);
  return NULL;
}

const char *lex_enum(const LexFields *fields, const char *key,
                     const char *const *table, int table_count,
                     const char *code, char *out, size_t cap)
{
  const char *raw = lex_text(fields, key);
  if (raw == NULL) {
    return "ARG_MISSING";
  }
  size_t length = strlen(raw);
  if (length + 1 > cap) {
    return code;
  }
  memcpy(out, raw, length + 1);
  lex_lower(out);
  for (int index = 0; index < table_count; index++) {
    if (strcmp(table[index], out) == 0) {
      return NULL;
    }
  }
  return code;
}

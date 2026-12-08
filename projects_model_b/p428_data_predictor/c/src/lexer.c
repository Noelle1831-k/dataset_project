#include "common.h"

void lex_upper(char *text) {
  size_t pos = 0;
  while (text[pos] != '\0') {
    text[pos] = (char)toupper((unsigned char)text[pos]);
    pos += 1;
  }
}

int lex_tokenize(const char *line, char tokens[][MAX_TOKEN_LEN]) {
  int count = 0;
  size_t pos = 0;
  while (line[pos] != '\0') {
    while (line[pos] != '\0' && isspace((unsigned char)line[pos])) pos += 1;
    if (line[pos] == '\0') break;
    size_t len = 0;
    while (line[pos] != '\0' && !isspace((unsigned char)line[pos])) {
      if (len + 1 >= MAX_TOKEN_LEN) return -1;
      tokens[count][len] = line[pos];
      len += 1;
      pos += 1;
    }
    tokens[count][len] = '\0';
    count += 1;
    if (count >= MAX_TOKENS) return -1;
  }
  return count;
}

bool lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out) {
  if (text == NULL || text[0] == '\0') return false;
  size_t pos = text[0] == '-' ? 1 : 0;
  if (text[pos] == '\0') return false;
  size_t digits = 0;
  int64_t value = 0;
  while (text[pos] != '\0') {
    if (!isdigit((unsigned char)text[pos])) return false;
    value = value * 10 + (text[pos] - '0');
    digits += 1;
    if (digits > 12) return false;
    pos += 1;
  }
  if (text[0] == '-') value = -value;
  if (value < low || value > high) return false;
  *out = value;
  return true;
}

bool lex_valid_ident(const char *text, int limit) {
  if (text == NULL) return false;
  size_t len = strlen(text);
  if (len == 0 || len > (size_t)limit) return false;
  if (!isalnum((unsigned char)text[0])) return false;
  for (size_t pos = 0; pos < len; pos += 1) {
    char ch = text[pos];
    if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') return false;
  }
  return true;
}

bool lex_parse_row(const char *text, int64_t *vals, int *nfeat) {
  if (text == NULL || text[0] == '\0') return false;
  char copy[MAX_TOKEN_LEN];
  if (strlen(text) >= sizeof(copy)) return false;
  strcpy(copy, text);
  int count = 0;
  char *start = copy;
  while (true) {
    char *comma = strchr(start, ',');
    if (comma != NULL) *comma = '\0';
    int64_t value = 0;
    if (!lex_parse_int(start, -1000, 1000, &value)) return false;
    if (count >= MAX_FEATURES) return false;
    vals[count] = value;
    count += 1;
    if (comma == NULL) break;
    start = comma + 1;
    if (*start == '\0') return false;
  }
  *nfeat = count;
  return count >= 1;
}

bool lex_split_pairs(char tokens[][MAX_TOKEN_LEN], int ntokens, LexPair *pairs, int *npairs) {
  int count = 0;
  for (int idx = 0; idx < ntokens; idx += 1) {
    char *eq = strchr(tokens[idx], '=');
    if (eq == NULL || strchr(eq + 1, '=') != NULL) return false;
    size_t klen = (size_t)(eq - tokens[idx]);
    if (klen == 0 || klen >= sizeof(pairs[count].key)) return false;
    memcpy(pairs[count].key, tokens[idx], klen);
    pairs[count].key[klen] = '\0';
    if (eq[1] == '\0') return false;
    strcpy(pairs[count].value, eq + 1);
    count += 1;
  }
  *npairs = count;
  return true;
}

bool lex_has_exact_keys(const LexPair *pairs, int npairs, const char *const *keys, int key_count) {
  if (npairs != key_count) return false;
  for (int need = 0; need < key_count; need += 1) {
    int seen = 0;
    for (int idx = 0; idx < npairs; idx += 1) {
      if (strcmp(pairs[idx].key, keys[need]) == 0) seen += 1;
    }
    if (seen != 1) return false;
  }
  for (int idx = 0; idx < npairs; idx += 1) {
    bool known = false;
    for (int need = 0; need < key_count; need += 1) {
      if (strcmp(pairs[idx].key, keys[need]) == 0) known = true;
    }
    if (!known) return false;
  }
  return true;
}

const char *lex_value(const LexPair *pairs, int npairs, const char *key) {
  for (int idx = 0; idx < npairs; idx += 1) {
    if (strcmp(pairs[idx].key, key) == 0) return pairs[idx].value;
  }
  return NULL;
}

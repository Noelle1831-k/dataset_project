#include "common.h"

static void lex_copy(char *dst, size_t cap, const char *src, size_t len) {
  if (len >= cap) len = cap - 1;
  memcpy(dst, src, len);
  dst[len] = '\0';
}

int lex_tokenize(char *line, Command *cmd, char *error) {
  char *p = line;
  while (*p && isspace((unsigned char)*p)) p++;
  if (!*p) return 0;
  cmd->nargs = 0;
  size_t n = 0;
  while (*p && !isspace((unsigned char)*p) && n < sizeof(cmd->cmd) - 1) {
    cmd->cmd[n++] = (char)toupper((unsigned char)*p++);
  }
  cmd->cmd[n] = '\0';
  while (*p) {
    while (*p && isspace((unsigned char)*p)) p++;
    if (!*p) break;
    char *token = p;
    while (*p && !isspace((unsigned char)*p)) p++;
    char *end = p, *eq = memchr(token, '=', (size_t)(end - token));
    if (!eq || memchr(eq + 1, '=', (size_t)(end - eq - 1)) || eq == token || eq + 1 == end) {
      strcpy(error, "ERR SYNTAX_ARGS"); return -1;
    }
    if (cmd->nargs >= MAX_ARGS) { strcpy(error, "ERR SYNTAX_ARGS"); return -1; }
    Pair *pair = &cmd->args[cmd->nargs];
    lex_copy(pair->key, sizeof(pair->key), token, (size_t)(eq - token));
    for (size_t i = 0; pair->key[i]; i++) pair->key[i] = (char)tolower((unsigned char)pair->key[i]);
    lex_copy(pair->val, sizeof(pair->val), eq + 1, (size_t)(end - eq - 1));
    for (int i = 0; i < cmd->nargs; i++) {
      if (strcmp(cmd->args[i].key, pair->key) == 0) {
        snprintf(error, 80, "ERR DUP_KEY key=%s", pair->key); return -1;
      }
    }
    cmd->nargs++;
  }
  return 1;
}

int lex_check_keys(const Command *cmd, const char *const *allowed, int count, char *error) {
  for (int i = 0; i < cmd->nargs; i++) {
    int found = 0;
    for (int j = 0; j < count; j++) if (strcmp(cmd->args[i].key, allowed[j]) == 0) found = 1;
    if (!found) { snprintf(error, 80, "ERR UNKNOWN_KEY key=%s", cmd->args[i].key); return 0; }
  }
  return 1;
}

int lex_parse_int(const char *raw, const char *key, int64_t low, int64_t high,
                  int64_t *out, char *error) {
  int sign = 1;
  const char *body = raw;
  if (*body == '-') { sign = -1; body++; }
  else if (*body == '+') body++;
  if (!*body) { snprintf(error, 80, "ERR BAD_ARG key=%s", key); return 0; }
  int64_t value = 0;
  for (; *body; body++) {
    if (!isdigit((unsigned char)*body)) { snprintf(error, 80, "ERR BAD_ARG key=%s", key); return 0; }
    int digit = *body - '0';
    if (value > (INT64_MAX - digit) / 10) { snprintf(error, 80, "ERR BAD_ARG key=%s", key); return 0; }
    value = value * 10 + digit;
  }
  value *= sign;
  if (value < low || value > high) { snprintf(error, 80, "ERR BAD_ARG key=%s", key); return 0; }
  *out = value;
  return 1;
}

const char *lex_find(const Command *cmd, const char *key) {
  for (int i = 0; i < cmd->nargs; i++) if (strcmp(cmd->args[i].key, key) == 0) return cmd->args[i].val;
  return NULL;
}

int lex_require(const Command *cmd, const char *key, const char **out, char *error) {
  const char *value = lex_find(cmd, key);
  if (!value) { snprintf(error, 80, "ERR MISSING_ARG key=%s", key); return 0; }
  *out = value;
  return 1;
}

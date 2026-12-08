#include "common.h"

static int valid_key(const char *key) {
  if (key[0] == '\0' || !islower((unsigned char)key[0])) return 0;
  for (const char *p = key; *p != '\0'; ++p) {
    if (!islower((unsigned char)*p) && !isdigit((unsigned char)*p) && *p != '_') return 0;
  }
  return 1;
}

static Pair *find_pair(ParsedLine *line, const char *key) {
  for (int i = 0; i < line->nargs; ++i) {
    if (strcmp(line->args[i].key, key) == 0) return &line->args[i];
  }
  return NULL;
}

StatusCode lex_parse_line(const char *raw, ParsedLine *out, int *blank) {
  char work[1024];
  *blank = 0;
  out->nargs = 0;
  out->command[0] = '\0';
  snprintf(work, sizeof(work), "%s", raw);
  char *start = work;
  while (*start != '\0' && isspace((unsigned char)*start)) ++start;
  if (*start == '\0' || *start == '#') { *blank = 1; return ST_OK; }
  char *save = NULL;
  char *token = strtok_r(start, " \t\r\n", &save);
  if (token == NULL || strlen(token) >= sizeof(out->command)) return ST_BAD_ARG;
  snprintf(out->command, sizeof(out->command), "%s", token);
  for (char *p = out->command; *p != '\0'; ++p) {
    *p = (char)toupper((unsigned char)*p);
    if (!isalpha((unsigned char)*p)) return ST_BAD_ARG;
  }
  while ((token = strtok_r(NULL, " \t\r\n", &save)) != NULL) {
    if (out->nargs >= MAX_ARGS) return ST_BAD_ARG;
    char *eq = strchr(token, '=');
    if (eq == NULL || strchr(eq + 1, '=') != NULL || eq == token || *(eq + 1) == '\0') return ST_BAD_ARG;
    *eq = '\0';
    if (!valid_key(token) || strlen(token) >= KEY_CAP || strlen(eq + 1) >= VALUE_CAP) return ST_BAD_ARG;
    if (find_pair(out, token) != NULL) return ST_BAD_ARG;
    snprintf(out->args[out->nargs].key, KEY_CAP, "%s", token);
    snprintf(out->args[out->nargs].value, VALUE_CAP, "%s", eq + 1);
    out->nargs += 1;
  }
  return ST_OK;
}

int lex_has_key(const ParsedLine *line, const char *key) {
  for (int i = 0; i < line->nargs; ++i) {
    if (strcmp(line->args[i].key, key) == 0) return 1;
  }
  return 0;
}

StatusCode lex_require_keys(const ParsedLine *line, const char *allowed[],
                            int nallowed, const char *required[], int nrequired) {
  for (int i = 0; i < line->nargs; ++i) {
    int found = 0;
    for (int j = 0; j < nallowed; ++j) if (strcmp(line->args[i].key, allowed[j]) == 0) found = 1;
    if (!found) return ST_BAD_ARG;
  }
  for (int i = 0; i < nrequired; ++i) if (!lex_has_key(line, required[i])) return ST_BAD_ARG;
  return ST_OK;
}

StatusCode lex_read_int(const ParsedLine *line, const char *key, int64_t low,
                        int64_t high, int required, int64_t fallback,
                        int64_t *out) {
  const char *raw = NULL;
  for (int i = 0; i < line->nargs; ++i) if (strcmp(line->args[i].key, key) == 0) raw = line->args[i].value;
  if (raw == NULL) {
    if (required) return ST_BAD_ARG;
    *out = fallback;
    return ST_OK;
  }
  const char *p = raw;
  if (*p == '+' || *p == '-') ++p;
  if (*p == '\0') return ST_BAD_ARG;
  for (; *p != '\0'; ++p) if (!isdigit((unsigned char)*p)) return ST_BAD_ARG;
  int64_t value = (int64_t)strtoll(raw, NULL, 10);
  if (value < low || value > high) return ST_BAD_ARG;
  *out = value;
  return ST_OK;
}

StatusCode lex_read_text(const ParsedLine *line, const char *key, int required,
                         const char *fallback, char *out, size_t cap) {
  const char *raw = NULL;
  for (int i = 0; i < line->nargs; ++i) if (strcmp(line->args[i].key, key) == 0) raw = line->args[i].value;
  if (raw == NULL) {
    if (required) return ST_BAD_ARG;
    snprintf(out, cap, "%s", fallback);
    return ST_OK;
  }
  snprintf(out, cap, "%s", raw);
  return ST_OK;
}

StatusCode lex_validate_id(const char *id) {
  size_t length = strlen(id);
  if (length == 0 || length >= ID_CAP) return ST_BAD_ARG;
  for (const char *p = id; *p != '\0'; ++p) {
    if (!islower((unsigned char)*p) && !isdigit((unsigned char)*p) && *p != '_') return ST_BAD_ARG;
  }
  return ST_OK;
}

const char *lex_status_name(StatusCode status) {
  static const char *names[] = {"OK", "BAD_ARG", "NOT_FOUND", "EXISTS",
                                "NOT_READY", "STATE", "METER", "RANGE", "UNKNOWN_CMD"};
  int index = (int)status;
  if (index < 0 || index > (int)ST_UNKNOWN_CMD) return "UNKNOWN_CMD";
  return names[index];
}

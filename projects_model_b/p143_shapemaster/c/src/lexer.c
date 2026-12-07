#include "common.h"
#include <errno.h>

static char error_code[16] = "BAD_ARG";

StatusCode lex_fail(StatusCode status, const char *code) {
  snprintf(error_code, sizeof(error_code), "%s", code);
  return status;
}

const char *lex_error_code(void) { return error_code; }

void lex_clear_error(void) { snprintf(error_code, sizeof(error_code), "%s", "BAD_ARG"); }

const char *lex_get(const ArgMap *args, const char *key) {
  int index;
  for (index = 0; index < args->count; ++index) {
    if (strcmp(args->keys[index], key) == 0) return args->vals[index];
  }
  return NULL;
}

int lex_has(const ArgMap *args, const char *key) { return lex_get(args, key) != NULL; }

StatusCode lex_ensure_keys(const ArgMap *args, const char *const *allowed, int allowed_count) {
  int index;
  int choice;
  for (index = 0; index < args->count; ++index) {
    int found = 0;
    for (choice = 0; choice < allowed_count; ++choice) {
      if (strcmp(args->keys[index], allowed[choice]) == 0) {
        found = 1;
        break;
      }
    }
    if (!found) return lex_fail(ST_BAD_ARG, "BAD_ARG");
  }
  return ST_OK;
}

static int valid_integer(const char *raw) {
  size_t index = 0;
  if (raw[0] == '-') index = 1;
  if (raw[index] == '\0') return 0;
  for (; raw[index] != '\0'; ++index) {
    if (!isdigit((unsigned char)raw[index])) return 0;
  }
  return 1;
}

static StatusCode parse_integer(const char *raw, i64 *out) {
  char *end = NULL;
  long long value;
  if (!valid_integer(raw)) return lex_fail(ST_BAD_ARG, "BAD_ARG");
  errno = 0;
  value = strtoll(raw, &end, 10);
  if (errno == ERANGE || end == NULL || *end != '\0') {
    return lex_fail(ST_BAD_ARG, "BAD_ARG");
  }
  *out = (i64)value;
  return ST_OK;
}

StatusCode lex_int_req(const ArgMap *args, const char *key, i64 low, i64 high, i64 *out) {
  const char *raw = lex_get(args, key);
  i64 value;
  if (raw == NULL) return lex_fail(ST_BAD_ARG, "BAD_ARG");
  if (parse_integer(raw, &value) != ST_OK) return ST_BAD_ARG;
  if (value < low || value > high) return lex_fail(ST_BAD_ARG, "RANGE");
  *out = value;
  return ST_OK;
}

StatusCode lex_int_opt(const ArgMap *args, const char *key, i64 low, i64 high,
                       i64 *out, int *present) {
  const char *raw = lex_get(args, key);
  i64 value;
  *present = raw != NULL;
  if (raw == NULL) return ST_OK;
  if (parse_integer(raw, &value) != ST_OK) return ST_BAD_ARG;
  if (value < low || value > high) return lex_fail(ST_BAD_ARG, "RANGE");
  *out = value;
  return ST_OK;
}

static StatusCode choose_enum(const char *raw, const char *const *choices, int choice_count,
                              char *out, size_t out_cap) {
  int index;
  for (index = 0; index < choice_count; ++index) {
    if (strcmp(raw, choices[index]) == 0) {
      if (strlen(raw) + 1 > out_cap) return lex_fail(ST_BAD_ARG, "BAD_ARG");
      snprintf(out, out_cap, "%s", raw);
      return ST_OK;
    }
  }
  return lex_fail(ST_BAD_ARG, "BAD_ARG");
}

StatusCode lex_enum_req(const ArgMap *args, const char *key,
                        const char *const *choices, int choice_count,
                        char *out, size_t out_cap) {
  const char *raw = lex_get(args, key);
  if (raw == NULL) return lex_fail(ST_BAD_ARG, "BAD_ARG");
  return choose_enum(raw, choices, choice_count, out, out_cap);
}

StatusCode lex_enum_opt(const ArgMap *args, const char *key,
                        const char *const *choices, int choice_count,
                        char *out, size_t out_cap, int *present) {
  const char *raw = lex_get(args, key);
  *present = raw != NULL;
  if (raw == NULL) return ST_OK;
  return choose_enum(raw, choices, choice_count, out, out_cap);
}

StatusCode lex_id(const ArgMap *args, char *out, size_t out_cap) {
  const char *raw = lex_get(args, "id");
  size_t index;
  size_t length;
  if (raw == NULL) return lex_fail(ST_BAD_ARG, "BAD_ARG");
  length = strlen(raw);
  if (length < 1 || length > 12 || length + 1 > out_cap) {
    return lex_fail(ST_BAD_ARG, "BAD_ARG");
  }
  for (index = 0; index < length; ++index) {
    unsigned char ch = (unsigned char)raw[index];
    if (!isalnum(ch) && ch != '_') return lex_fail(ST_BAD_ARG, "BAD_ARG");
  }
  snprintf(out, out_cap, "%s", raw);
  return ST_OK;
}

StatusCode lex_parse_line(const char *line, char *command, size_t command_cap, ArgMap *args) {
  char work[1024];
  char *token;
  size_t length = strlen(line);
  args->count = 0;
  if (length == 0 || length >= sizeof(work)) return lex_fail(ST_BAD_ARG, "SYNTAX");
  snprintf(work, sizeof(work), "%s", line);
  token = strtok(work, " \t\r\n");
  if (token == NULL || strlen(token) + 1 > command_cap) {
    return lex_fail(ST_BAD_ARG, "SYNTAX");
  }
  snprintf(command, command_cap, "%s", token);
  for (length = 0; command[length] != '\0'; ++length) {
    command[length] = (char)toupper((unsigned char)command[length]);
  }
  token = strtok(NULL, " \t\r\n");
  while (token != NULL) {
    char *equals = strchr(token, '=');
    char key[MAX_KEY];
    size_t key_length;
    size_t value_length;
    int index;
    if (equals == NULL || strchr(equals + 1, '=') != NULL || args->count >= MAX_ARGS) {
      return lex_fail(ST_BAD_ARG, "SYNTAX");
    }
    key_length = (size_t)(equals - token);
    value_length = strlen(equals + 1);
    if (key_length == 0 || key_length >= MAX_KEY || value_length == 0 ||
        value_length >= MAX_VALUE) {
      return lex_fail(ST_BAD_ARG, "SYNTAX");
    }
    memcpy(key, token, key_length);
    key[key_length] = '\0';
    for (index = 0; index < (int)key_length; ++index) {
      key[index] = (char)tolower((unsigned char)key[index]);
    }
    for (index = 0; index < args->count; ++index) {
      if (strcmp(args->keys[index], key) == 0) return lex_fail(ST_BAD_ARG, "SYNTAX");
    }
    snprintf(args->keys[args->count], MAX_KEY, "%s", key);
    snprintf(args->vals[args->count], MAX_VALUE, "%s", equals + 1);
    args->count += 1;
    token = strtok(NULL, " \t\r\n");
  }
  return ST_OK;
}

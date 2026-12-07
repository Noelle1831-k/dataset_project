#include "common.h"

#define MAX_TOKENS 64

static bool lower_word(const char *text) {
  size_t index = 0;
  if (text[0] == '\0') {
    return false;
  }
  for (index = 0; text[index] != '\0'; ++index) {
    if (text[index] < 'a' || text[index] > 'z') {
      return false;
    }
  }
  return true;
}

static bool upper_word(const char *text) {
  size_t index = 0;
  if (text[0] == '\0') {
    return false;
  }
  for (index = 0; text[index] != '\0'; ++index) {
    if (text[index] < 'A' || text[index] > 'Z') {
      return false;
    }
  }
  return true;
}

static int split_tokens(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
  int count = 0;
  size_t index = 0;
  while (line[index] != '\0') {
    size_t start = 0;
    size_t length = 0;
    while (line[index] != '\0' && isspace((unsigned char)line[index]) != 0) {
      ++index;
    }
    start = index;
    while (line[index] != '\0' && isspace((unsigned char)line[index]) == 0) {
      ++index;
    }
    length = index - start;
    if (length == 0) {
      continue;
    }
    if (count >= max_tokens || length >= MAX_TOKEN) {
      return -1;
    }
    memcpy(tokens[count], line + start, length);
    tokens[count][length] = '\0';
    count += 1;
  }
  return count;
}

bool lex_is_blank(const char *line) {
  size_t index = 0;
  for (index = 0; line[index] != '\0'; ++index) {
    if (isspace((unsigned char)line[index]) == 0) {
      return false;
    }
  }
  return true;
}

bool lex_decode_int(const char *raw, int64_t *out) {
  size_t index = 0;
  size_t digits = 0;
  bool negative = false;
  int64_t value = 0;
  if (raw[0] == '\0') {
    return false;
  }
  if (raw[0] == '-') {
    negative = true;
    index = 1;
  }
  digits = strlen(raw) - index;
  if (digits == 0 || digits > 9) {
    return false;
  }
  for (; raw[index] != '\0'; ++index) {
    if (raw[index] < '0' || raw[index] > '9') {
      return false;
    }
    value = value * 10 + (int64_t)(raw[index] - '0');
  }
  if (negative) {
    value = -value;
  }
  if (value < -MAX_ARG_VALUE || value > MAX_ARG_VALUE) {
    return false;
  }
  *out = value;
  return true;
}

StatusCode lex_parse(const char *line, ParsedLine *out) {
  char tokens[MAX_TOKENS][MAX_TOKEN];
  int count = 0;
  int index = 0;
  out->verb[0] = '\0';
  out->npairs = 0;
  out->error[0] = '\0';
  count = split_tokens(line, tokens, MAX_TOKENS);
  if (count == 0) {
    strcpy(out->error, "EMPTY");
    return ST_EMPTY;
  }
  if (count < 0) {
    strcpy(out->error, "SYNTAX");
    return ST_BAD_ARG;
  }
  strcpy(out->verb, tokens[0]);
  for (index = 1; index < count; ++index) {
    char *cut = strchr(tokens[index], '=');
    size_t key_len = 0;
    int existing = 0;
    int pair = 0;
    if (cut == NULL) {
      strcpy(out->error, "SYNTAX");
      return ST_BAD_ARG;
    }
    key_len = (size_t)(cut - tokens[index]);
    if (key_len == 0 || key_len >= MAX_TOKEN || out->npairs >= MAX_PAIRS) {
      strcpy(out->error, "SYNTAX");
      return ST_BAD_ARG;
    }
    for (pair = 0; pair < out->npairs; ++pair) {
      if (strncmp(out->pairs[pair].key, tokens[index], key_len) == 0 &&
          out->pairs[pair].key[key_len] == '\0') {
        existing = 1;
      }
    }
    if (existing) {
      strcpy(out->error, "SYNTAX");
      return ST_BAD_ARG;
    }
    memcpy(out->pairs[out->npairs].key, tokens[index], key_len);
    out->pairs[out->npairs].key[key_len] = '\0';
    if (!lower_word(out->pairs[out->npairs].key)) {
      strcpy(out->error, "SYNTAX");
      return ST_BAD_ARG;
    }
    if (strlen(cut + 1) >= MAX_TOKEN) {
      strcpy(out->error, "SYNTAX");
      return ST_BAD_ARG;
    }
    strcpy(out->pairs[out->npairs].value, cut + 1);
    out->npairs += 1;
  }
  if (!upper_word(out->verb)) {
    out->verb[0] = '\0';
    out->npairs = 0;
    strcpy(out->error, "SYNTAX");
    return ST_BAD_ARG;
  }
  return ST_OK;
}

int lex_find(const ParsedLine *line, const char *key) {
  int index = 0;
  for (index = 0; index < line->npairs; ++index) {
    if (strcmp(line->pairs[index].key, key) == 0) {
      return index;
    }
  }
  return -1;
}

int lex_int_arg(const ParsedLine *line, const char *key, int64_t *out, const char **error) {
  int index = lex_find(line, key);
  if (index < 0) {
    *error = "BAD_ARG";
    return 0;
  }
  if (!lex_decode_int(line->pairs[index].value, out)) {
    *error = "BAD_VALUE";
    return 0;
  }
  return 1;
}

int lex_opt_int_arg(const ParsedLine *line, const char *key, int64_t *out,
                    const char **error) {
  int index = lex_find(line, key);
  if (index < 0) {
    return 1;
  }
  if (!lex_decode_int(line->pairs[index].value, out)) {
    *error = "BAD_VALUE";
    return 0;
  }
  return 1;
}

int lex_word_arg(const ParsedLine *line, const char *key, char *out, size_t cap,
                 const char **error) {
  int index = lex_find(line, key);
  const char *raw = NULL;
  if (index < 0) {
    *error = "BAD_ARG";
    return 0;
  }
  raw = line->pairs[index].value;
  if (raw[0] == '\0' || strlen(raw) >= cap || !lower_word(raw)) {
    *error = "BAD_VALUE";
    return 0;
  }
  strcpy(out, raw);
  return 1;
}

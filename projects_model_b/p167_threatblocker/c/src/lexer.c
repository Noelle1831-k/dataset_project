#include "common.h"

StatusCode lex_split(const char *line, char *command, size_t command_cap,
                     Field *fields, int *field_count) {
  char work[LEX_LINE_MAX];
  size_t begin = 0;
  size_t stop = 0;
  size_t length;
  *field_count = 0;
  command[0] = '\0';
  length = strlen(line);
  if (length >= sizeof(work)) {
    return ST_BAD_ARG;
  }
  memcpy(work, line, length + 1);
  stop = length;
  while (begin < stop && isspace((unsigned char)work[begin]) != 0) {
    ++begin;
  }
  while (stop > begin && isspace((unsigned char)work[stop - 1]) != 0) {
    --stop;
  }
  work[stop] = '\0';
  if (begin >= stop) {
    return ST_OK;
  }
  {
    size_t cursor = begin;
    size_t edge = begin;
    size_t token = 0;
    while (edge < stop && isspace((unsigned char)work[edge]) == 0) {
      ++edge;
    }
    if (edge - cursor >= command_cap) {
      return ST_BAD_ARG;
    }
    memcpy(command, work + cursor, edge - cursor);
    command[edge - cursor] = '\0';
    for (size_t i = 0; command[i] != '\0'; ++i) {
      command[i] = (char)toupper((unsigned char)command[i]);
    }
    cursor = edge;
    while (cursor < stop) {
      char *piece;
      char *equal;
      char key[LEX_MAX_KEY];
      char value[LEX_MAX_VALUE];
      size_t key_len;
      size_t value_len;
      while (cursor < stop && isspace((unsigned char)work[cursor]) != 0) {
        ++cursor;
      }
      if (cursor >= stop) {
        break;
      }
      edge = cursor;
      while (edge < stop && isspace((unsigned char)work[edge]) == 0) {
        ++edge;
      }
      work[edge] = '\0';
      piece = work + cursor;
      equal = strchr(piece, '=');
      if (equal == NULL || equal == piece || equal[1] == '\0') {
        return ST_SYNTAX;
      }
      key_len = (size_t)(equal - piece);
      value_len = strlen(equal + 1);
      if (key_len >= LEX_MAX_KEY) {
        return ST_UNKNOWN_FIELD;
      }
      if (value_len >= LEX_MAX_VALUE) {
        return ST_BAD_ARG;
      }
      memcpy(key, piece, key_len);
      key[key_len] = '\0';
      memcpy(value, equal + 1, value_len + 1);
      for (size_t i = 0; i < key_len; ++i) {
        if (isalnum((unsigned char)key[i]) == 0 && key[i] != '_') {
          return ST_SYNTAX;
        }
        key[i] = (char)tolower((unsigned char)key[i]);
      }
      if (token >= LEX_MAX_FIELDS) {
        return ST_SYNTAX;
      }
      for (size_t i = 0; i < token; ++i) {
        if (strcmp(fields[i].key, key) == 0) {
          return ST_SYNTAX;
        }
      }
      memcpy(fields[token].key, key, key_len + 1);
      memcpy(fields[token].value, value, value_len + 1);
      ++token;
      *field_count = (int)token;
      cursor = edge + 1;
    }
  }
  return ST_OK;
}

StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *out) {
  size_t length = strlen(text);
  int64_t value = 0;
  if (length == 0 || length > 12) {
    return ST_BAD_ARG;
  }
  for (size_t i = 0; i < length; ++i) {
    if (text[i] < '0' || text[i] > '9') {
      return ST_BAD_ARG;
    }
    value = value * 10 + (int64_t)(text[i] - '0');
  }
  if (value < low || value > high) {
    return ST_BAD_ARG;
  }
  *out = value;
  return ST_OK;
}

StatusCode lex_enum(const char *text, const char *const *allowed, int allowed_count,
                   char *out, size_t cap) {
  size_t length = strlen(text);
  char upper[LEX_MAX_VALUE];
  if (length >= sizeof(upper) || length == 0) {
    return ST_BAD_ARG;
  }
  for (size_t i = 0; i <= length; ++i) {
    upper[i] = (char)toupper((unsigned char)text[i]);
  }
  for (int i = 0; i < allowed_count; ++i) {
    if (strcmp(upper, allowed[i]) == 0) {
      if (length >= cap) {
        return ST_BAD_ARG;
      }
      memcpy(out, upper, length + 1);
      return ST_OK;
    }
  }
  return ST_BAD_ARG;
}

StatusCode lex_id(const char *text, char *out, size_t cap) {
  size_t length = strlen(text);
  if (length < 1 || length > ID_MAX_LEN || length >= cap) {
    return ST_BAD_ARG;
  }
  for (size_t i = 0; i < length; ++i) {
    if (isalnum((unsigned char)text[i]) == 0 && text[i] != '_' && text[i] != '-') {
      return ST_BAD_ARG;
    }
  }
  memcpy(out, text, length + 1);
  return ST_OK;
}

const char *lex_error(StatusCode status) {
  switch (status) {
    case ST_SYNTAX:
      return "ERR SYNTAX";
    case ST_BAD_ARG:
      return "ERR BAD_ARG";
    case ST_UNKNOWN_FIELD:
      return "ERR UNKNOWN_FIELD";
    case ST_MISSING_FIELD:
      return "ERR MISSING_FIELD";
    case ST_DUPLICATE:
      return "ERR DUPLICATE";
    case ST_NOT_FOUND:
      return "ERR NOT_FOUND";
    case ST_CONFLICT:
      return "ERR STATE_CONFLICT";
    case ST_POLICY:
      return "ERR POLICY_DENIED";
    case ST_NO_HISTORY:
      return "ERR INSUFFICIENT_HISTORY";
    case ST_UNKNOWN_COMMAND:
      return "ERR UNKNOWN_COMMAND";
    case ST_OK:
      break;
  }
  return "ERR BAD_ARG";
}

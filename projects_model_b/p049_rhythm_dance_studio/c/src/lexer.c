#include "common.h"

void lex_upper(char *text) {
  size_t i;
  for (i = 0; text[i] != '\0'; ++i) {
    if (text[i] >= 'a' && text[i] <= 'z') {
      text[i] = (char)(text[i] - ('a' - 'A'));
    }
  }
}

static bool lex_space(char ch) {
  return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r';
}

int lex_split(const char *line, char tokens[][LEX_TOKEN_MAX], int max_tokens) {
  const char *scan = line;
  int count = 0;
  while (*scan != '\0') {
    int len = 0;
    bool overflow = false;
    while (lex_space(*scan)) {
      ++scan;
    }
    if (*scan == '\0' || count >= max_tokens) {
      break;
    }
    while (*scan != '\0' && !lex_space(*scan)) {
      if (len < LEX_TOKEN_MAX - 1) {
        tokens[count][len] = *scan;
        ++len;
      } else {
        overflow = true;
      }
      ++scan;
    }
    tokens[count][len] = '\0';
    if (overflow) {
      tokens[count][0] = '\0';
    }
    ++count;
  }
  return count;
}

const char *lex_parse_int(const char *token, int64_t low, int64_t high, int64_t *out) {
  int64_t value = 0;
  size_t i;
  if (token[0] == '\0') {
    return "ARG_TYPE";
  }
  for (i = 0; token[i] != '\0'; ++i) {
    if (token[i] < '0' || token[i] > '9') {
      return "ARG_TYPE";
    }
    value = value * 10 + (int64_t)(token[i] - '0');
    if (value > high) {
      return "ARG_RANGE";
    }
  }
  if (value < low) {
    return "ARG_RANGE";
  }
  *out = value;
  return NULL;
}

bool lex_valid_id(const char *token) {
  size_t len = strlen(token);
  size_t i;
  if (len < 1 || len > 16) {
    return false;
  }
  for (i = 0; i < len; ++i) {
    char ch = token[i];
    bool digit = ch >= '0' && ch <= '9';
    bool upper = ch >= 'A' && ch <= 'Z';
    bool lower = ch >= 'a' && ch <= 'z';
    if (!(digit || upper || lower || ch == '_')) {
      return false;
    }
  }
  return true;
}

void lex_decode(char tokens[][LEX_TOKEN_MAX], int count, Lexed *out) {
  char head[LEX_TOKEN_MAX];
  int arity = -1;
  int i;
  out->error = NULL;
  out->argc = 0;
  out->cmd = CMD_NONE;
  snprintf(head, sizeof head, "%s", tokens[0]);
  lex_upper(head);
  if (strcmp(head, "REGISTER") == 0) {
    out->cmd = CMD_REGISTER;
    arity = 4;
  } else if (strcmp(head, "UPDATE") == 0) {
    out->cmd = CMD_UPDATE;
    arity = 3;
  } else if (strcmp(head, "REMOVE") == 0) {
    out->cmd = CMD_REMOVE;
    arity = 1;
  } else if (strcmp(head, "ROLLBACK") == 0) {
    out->cmd = CMD_ROLLBACK;
    arity = 1;
  } else if (strcmp(head, "FILTER") == 0) {
    out->cmd = CMD_FILTER;
    arity = 3;
  } else if (strcmp(head, "LEADERBOARD") == 0) {
    out->cmd = CMD_LEADERBOARD;
    arity = 1;
  } else if (strcmp(head, "REPORT") == 0) {
    out->cmd = CMD_REPORT;
    arity = 0;
  } else if (strcmp(head, "EXIT") == 0 || strcmp(head, "QUIT") == 0) {
    out->cmd = CMD_EXIT;
    arity = 0;
  }
  if (arity < 0) {
    out->error = "UNKNOWN_CMD";
    return;
  }
  if (count - 1 != arity) {
    out->error = "SYNTAX";
    return;
  }
  out->argc = arity;
  for (i = 0; i < arity; ++i) {
    snprintf(out->args[i], LEX_TOKEN_MAX, "%s", tokens[i + 1]);
  }
}

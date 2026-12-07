#include "common.h"

static void upper_copy(const char *source, char *dest, size_t size) {
  size_t index = 0;
  while (source[index] != '\0' && index + 1 < size) {
    dest[index] = (char)toupper((unsigned char)source[index]);
    index++;
  }
  dest[index] = '\0';
}

const char *st_code(StatusCode status) {
  switch (status) {
    case ST_OK:
      return "OK";
    case ST_BAD_ARG:
      return "ARG";
    case ST_NOT_FOUND:
      return "NOTFOUND";
    case ST_EMPTY:
      return "EMPTY";
    case ST_SYNTAX:
      return "SYNTAX";
    case ST_DUPLICATE:
      return "DUPLICATE";
    case ST_EXISTS:
      return "EXISTS";
    case ST_TRANSITION:
      return "TRANSITION";
    case ST_FULL:
      return "ARG";
  }
  return "ARG";
}

static StatusCode handle_filter(Engine *engine, char tokens[][MAX_TOKEN_LEN],
                                int start, int end, LineSink *sink) {
  static const char *allowed[] = {"status", "min_severity", "min_confidence",
                                  "source", "limit"};
  PairList pairs;
  StatusCode status = lex_parse_pairs(tokens, start, end, allowed, 5, &pairs);
  if (status != ST_OK) {
    return status;
  }
  char status_text[10];
  snprintf(status_text, sizeof status_text, "%s", "ANY");
  const char *value = lex_find(&pairs, "status");
  if (value != NULL) {
    status = dom_parse_filter_status(value, status_text);
    if (status != ST_OK) {
      return status;
    }
  }
  int64_t parsed = 0;
  int min_severity = 1;
  int min_confidence = 0;
  int limit = 200;
  value = lex_find(&pairs, "min_severity");
  if (value != NULL) {
    status = lex_parse_uint(value, 1, 5, &parsed);
    if (status != ST_OK) {
      return status;
    }
    min_severity = (int)parsed;
  }
  value = lex_find(&pairs, "min_confidence");
  if (value != NULL) {
    status = lex_parse_uint(value, 0, 10000, &parsed);
    if (status != ST_OK) {
      return status;
    }
    min_confidence = (int)parsed;
  }
  char source[32];
  snprintf(source, sizeof source, "%s", "");
  bool has_source = false;
  value = lex_find(&pairs, "source");
  if (value != NULL) {
    status = lex_parse_source(value, source);
    if (status != ST_OK) {
      return status;
    }
    has_source = true;
  }
  value = lex_find(&pairs, "limit");
  if (value != NULL) {
    status = lex_parse_uint(value, 1, 200, &parsed);
    if (status != ST_OK) {
      return status;
    }
    limit = (int)parsed;
  }
  Threat snapshot[MAX_RECORDS];
  int snapshot_count = 0;
  reg_snapshot(&engine->registry, snapshot, &snapshot_count);
  Threat hits[MAX_RECORDS];
  int hit_count = srch_filter(snapshot, snapshot_count, status_text, min_severity,
                              min_confidence, source, has_source, limit, hits);
  snprintf(sink->lines[0], MAX_LINE, "OK FILTER count=%d", hit_count);
  sink->count = 1;
  for (int index = 0; index < hit_count; index++) {
    met_format_record(&hits[index], sink->lines[sink->count]);
    sink->count++;
  }
  return ST_OK;
}

static StatusCode handle_leaderboard(Engine *engine, char tokens[][MAX_TOKEN_LEN],
                                     int start, int end, LineSink *sink) {
  if (end - start > 1) {
    return ST_SYNTAX;
  }
  int64_t parsed = 3;
  if (start < end) {
    StatusCode status = lex_parse_uint(tokens[start], 1, 50, &parsed);
    if (status != ST_OK) {
      return status;
    }
  }
  Threat snapshot[MAX_RECORDS];
  int snapshot_count = 0;
  reg_snapshot(&engine->registry, snapshot, &snapshot_count);
  Threat ranked[MAX_RECORDS];
  int ranked_count = srch_top_open(snapshot, snapshot_count, (int)parsed, ranked);
  snprintf(sink->lines[0], MAX_LINE, "OK LEADERBOARD count=%d", ranked_count);
  sink->count = 1;
  for (int index = 0; index < ranked_count; index++) {
    met_format_rank(index + 1, &ranked[index], sink->lines[sink->count]);
    sink->count++;
  }
  return ST_OK;
}

static StatusCode handle_report(Engine *engine, char tokens[][MAX_TOKEN_LEN],
                                int start, int end, LineSink *sink) {
  (void)tokens;
  if (end > start) {
    return ST_SYNTAX;
  }
  Threat snapshot[MAX_RECORDS];
  int snapshot_count = 0;
  reg_snapshot(&engine->registry, snapshot, &snapshot_count);
  ReportStats stats;
  met_compute(snapshot, snapshot_count, &stats);
  met_format_report(&stats, sink->lines[0]);
  sink->count = 1;
  return ST_OK;
}

static StatusCode dispatch(Engine *engine, char tokens[][MAX_TOKEN_LEN],
                           int token_count, LineSink *sink) {
  char command[MAX_TOKEN_LEN];
  upper_copy(tokens[0], command, sizeof command);
  if (strcmp(command, "REGISTER") == 0) {
    return ops_register(engine, tokens, 1, token_count, sink);
  }
  if (strcmp(command, "UPDATE") == 0) {
    return ops_update(engine, tokens, 1, token_count, sink);
  }
  if (strcmp(command, "REMOVE") == 0) {
    return ops_remove(engine, tokens, 1, token_count, sink);
  }
  if (strcmp(command, "ROLLBACK") == 0) {
    return ops_rollback(engine, tokens, 1, token_count, sink);
  }
  if (strcmp(command, "FILTER") == 0) {
    return handle_filter(engine, tokens, 1, token_count, sink);
  }
  if (strcmp(command, "LEADERBOARD") == 0) {
    return handle_leaderboard(engine, tokens, 1, token_count, sink);
  }
  if (strcmp(command, "REPORT") == 0) {
    return handle_report(engine, tokens, 1, token_count, sink);
  }
  return ST_SYNTAX;
}

int main(void) {
  Engine *engine = (Engine *)calloc(1, sizeof(Engine));
  LineSink *sink = (LineSink *)calloc(1, sizeof(LineSink));
  if (engine == NULL || sink == NULL) {
    free(engine);
    free(sink);
    return 0;
  }
  reg_init(&engine->registry);
  jrn_init(&engine->journal);
  char line[MAX_INPUT_LINE];
  while (fgets(line, sizeof line, stdin) != NULL) {
    char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
    int token_count = lex_tokenize(line, tokens);
    if (token_count < 0) {
      printf("ERR SYNTAX\n");
      continue;
    }
    if (token_count == 0) {
      continue;
    }
    char command[MAX_TOKEN_LEN];
    upper_copy(tokens[0], command, sizeof command);
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
      if (token_count > 1) {
        printf("ERR SYNTAX\n");
        continue;
      }
      break;
    }
    sink->count = 0;
    StatusCode status = dispatch(engine, tokens, token_count, sink);
    if (status != ST_OK) {
      printf("ERR %s\n", st_code(status));
      continue;
    }
    for (int index = 0; index < sink->count; index++) {
      fputs(sink->lines[index], stdout);
      fputc('\n', stdout);
    }
  }
  free(sink);
  free(engine);
  return 0;
}

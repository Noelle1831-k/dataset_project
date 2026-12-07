#include "common.h"

static bool line_blank(const char *line) {
  size_t index;
  for (index = 0; line[index] != '\0'; index += 1) {
    if (!isspace((unsigned char)line[index])) {
      return false;
    }
  }
  return true;
}

static StatusCode handle_rank(const Registry *reg, const Pair *pairs, int pair_count,
                              LineBuf *out) {
  static const char *const keys[] = {"track", "k"};
  const char *values[2];
  char track_id[SM_ID_MAX + 1];
  int64_t raw;
  int64_t limit;
  RankEntry *entries;
  int entry_count = 0;
  StatusCode status = lex_require(pairs, pair_count, keys, 2, values);
  if (status != ST_OK) {
    return status;
  }
  status = lex_parse_id(values[0], track_id);
  if (status != ST_OK) {
    return status;
  }
  if (!reg_has_track(reg, track_id)) {
    return ST_NOT_FOUND;
  }
  status = lex_parse_int(values[1], &raw);
  if (status != ST_OK) {
    return status;
  }
  status = lex_bounded(raw, SM_K_LOW, SM_K_HIGH, &limit);
  if (status != ST_OK) {
    return status;
  }
  entries = (RankEntry *)malloc(sizeof(RankEntry) * (size_t)(reg->lap_count > 0 ? reg->lap_count : 1));
  if (entries == NULL) {
    return ST_STATE;
  }
  status = srch_rank(reg, track_id, limit, entries, &entry_count);
  if (status == ST_OK && entry_count == 0) {
    status = ST_EMPTY;
  }
  if (status == ST_OK) {
    status = srch_format_rank(reg, track_id, entries, entry_count, out);
  }
  free(entries);
  return status;
}

static StatusCode handle_rollback(Registry *reg, Journal *journal, const Pair *pairs,
                                  int pair_count, LineBuf *out) {
  static const char *const keys[] = {"steps"};
  const char *values[1];
  int64_t raw;
  int64_t steps;
  Registry snapshot;
  Counts counts;
  char line[128];
  StatusCode status = lex_require(pairs, pair_count, keys, 1, values);
  if (status != ST_OK) {
    return status;
  }
  status = lex_parse_int(values[0], &raw);
  if (status != ST_OK) {
    return status;
  }
  status = lex_bounded(raw, SM_STEPS_LOW, SM_STEPS_HIGH, &steps);
  if (status != ST_OK) {
    return status;
  }
  if (steps > (int64_t)jrn_depth(journal)) {
    return ST_RANGE;
  }
  status = jrn_target(journal, (int)steps, &snapshot);
  if (status != ST_OK) {
    return status;
  }
  reg_restore(reg, &snapshot);
  reg_free(&snapshot);
  jrn_rewind(journal, (int)steps);
  reg_counts(reg, &counts);
  snprintf(line, sizeof(line),
           "ROLLBACK steps=%" PRId64 " cars=%" PRId64 " tracks=%" PRId64 " laps=%" PRId64,
           steps, counts.cars, counts.tracks, counts.laps);
  lb_push(out, line);
  return ST_OK;
}

static StatusCode route_command(Registry *reg, Journal *journal, const char *command,
                                const Pair *pairs, int pair_count, LineBuf *out) {
  if (strcmp(command, "REGISTER") == 0) {
    return ops_register(reg, journal, pairs, pair_count, out);
  }
  if (strcmp(command, "TRACK") == 0) {
    return ops_track(reg, journal, pairs, pair_count, out);
  }
  if (strcmp(command, "LAP") == 0) {
    return ops_lap(reg, journal, pairs, pair_count, out);
  }
  if (strcmp(command, "FORM") == 0) {
    return ops_form(reg, pairs, pair_count, out);
  }
  if (strcmp(command, "RANK") == 0) {
    return handle_rank(reg, pairs, pair_count, out);
  }
  if (strcmp(command, "REPORT") == 0) {
    static const char *const keys[] = {NULL};
    const char *values[1];
    StatusCode status = lex_require(pairs, pair_count, keys, 0, values);
    if (status != ST_OK) {
      return status;
    }
    return met_format_report(reg, out);
  }
  if (strcmp(command, "ROLLBACK") == 0) {
    return handle_rollback(reg, journal, pairs, pair_count, out);
  }
  return ST_BAD_SYNTAX;
}

int main(void) {
  Registry registry;
  Journal journal;
  char line[SM_LINE_MAX + 2];
  bool stop = false;
  reg_init(&registry);
  if (jrn_init(&journal, 2048) != ST_OK) {
    printf("ERR STATE\n");
    return 0;
  }
  while (!stop && fgets(line, sizeof(line), stdin) != NULL) {
    size_t length = strlen(line);
    char command[32];
    Pair pairs[SM_MAX_PAIRS];
    int pair_count = 0;
    LineBuf out;
    StatusCode status;
    if (length > 0 && line[length - 1] == '\n') {
      length -= 1;
      line[length] = '\0';
    }
    if (length > 0 && line[length - 1] == '\r') {
      length -= 1;
      line[length] = '\0';
    }
    if (line_blank(line)) {
      continue;
    }
    status = lex_decode(line, command, pairs, &pair_count);
    if (status != ST_OK) {
      printf("ERR %s\n", lex_error_code(status));
      continue;
    }
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
      stop = true;
      continue;
    }
    out.count = 0;
    status = route_command(&registry, &journal, command, pairs, pair_count, &out);
    if (status != ST_OK) {
      printf("ERR %s\n", lex_error_code(status));
    } else {
      int index;
      for (index = 0; index < out.count; index += 1) {
        printf("%s\n", out.items[index]);
      }
    }
    lb_clear(&out);
  }
  jrn_free(&journal);
  reg_free(&registry);
  return 0;
}

#include "common.h"

static StatusCode handle_filter(Engine *engine, const ParsedLine *line)
{
  const char *allowed[] = {"min", "max", "parity", "order", "top"};
  StatusCode status = lex_require_params(line, allowed, 5, NULL, 0);
  if (status != ST_OK) {
    return status;
  }
  if (!engine->initialized) {
    return ST_STATE;
  }
  int64_t minimum = -999999;
  int64_t maximum = 999999;
  int64_t top = 0;
  status = lex_optional_int(line, "min", -999999, 999999, -999999, &minimum);
  if (status != ST_OK) {
    return status;
  }
  status = lex_optional_int(line, "max", -999999, 999999, 999999, &maximum);
  if (status != ST_OK) {
    return status;
  }
  if (minimum > maximum) {
    return ST_BOUNDS;
  }
  const char *parity_choices[] = {"any", "even", "odd"};
  const char *order_choices[] = {"asc", "desc"};
  char parity[8];
  char order[8];
  status = lex_text_param(line, "parity", parity_choices, 3, "any", parity);
  if (status != ST_OK) {
    return status;
  }
  status = lex_text_param(line, "order", order_choices, 2, "asc", order);
  if (status != ST_OK) {
    return status;
  }
  status = lex_optional_int(line, "top", 1, 256, 0, &top);
  if (status != ST_OK) {
    return status;
  }
  SearchResult result;
  srch_filter(&engine->registry, minimum, maximum, parity, order, top, &result);
  char buffer[512];
  for (int i = 0; i < result.count; i++) {
    met_format_entry(&result.entries[i], buffer, sizeof(buffer));
    printf("%s\n", buffer);
  }
  met_format_filter(result.count, result.sum, result.top, buffer, sizeof(buffer));
  printf("%s\n", buffer);
  return ST_OK;
}

static StatusCode handle_report(Engine *engine, const ParsedLine *line)
{
  const char *allowed[] = {"detail"};
  StatusCode status = lex_require_params(line, allowed, 1, NULL, 0);
  if (status != ST_OK) {
    return status;
  }
  if (!engine->initialized) {
    return ST_STATE;
  }
  int64_t detail = 0;
  status = lex_optional_int(line, "detail", 0, 1, 0, &detail);
  if (status != ST_OK) {
    return status;
  }
  int64_t values[MAX_ENTRIES];
  int count = reg_values(&engine->registry, values, MAX_ENTRIES);
  Stats stats;
  met_calculate(values, count, engine->target, &stats);
  char buffer[512];
  if (detail == 1) {
    for (int i = 0; i < engine->registry.count; i++) {
      met_format_entry(&engine->registry.entries[i], buffer, sizeof(buffer));
      printf("%s\n", buffer);
    }
  }
  bool alert = ops_alert(engine, stats.matched, stats.count);
  met_format_report(&stats, engine->target, engine->passes, engine->revision, alert,
                    buffer, sizeof(buffer));
  printf("%s\n", buffer);
  return ST_OK;
}

static StatusCode handle_command(Engine *engine, const ParsedLine *line, bool *stop)
{
  *stop = false;
  if (strcmp(line->command, "exit") == 0 || strcmp(line->command, "quit") == 0) {
    StatusCode status = lex_require_params(line, NULL, 0, NULL, 0);
    if (status != ST_OK) {
      return status;
    }
    *stop = true;
    return ST_OK;
  }
  if (strcmp(line->command, "init") == 0) {
    const char *allowed[] = {"level", "mode"};
    const char *required[] = {"level", "mode"};
    StatusCode status = lex_require_params(line, allowed, 2, required, 2);
    if (status != ST_OK) {
      return status;
    }
    int64_t level = 0;
    char mode[8];
    status = lex_decode_int(lex_get(line, "level"), 1, 5, &level);
    if (status != ST_OK) {
      return status;
    }
    const char *mode_choices[] = {"asc", "desc"};
    status = lex_text_param(line, "mode", mode_choices, 2, NULL, mode);
    if (status != ST_OK) {
      return status;
    }
    status = ops_init(engine, level, mode);
    if (status != ST_OK) {
      return status;
    }
    printf("OK INIT level=%" PRId64 " mode=%s target=%" PRId64 "\n",
           engine->level, engine->mode, engine->target);
    return ST_OK;
  }
  if (strcmp(line->command, "add") == 0) {
    const char *allowed[] = {"value"};
    const char *required[] = {"value"};
    StatusCode status = lex_require_params(line, allowed, 1, required, 1);
    if (status != ST_OK) {
      return status;
    }
    int64_t value = 0;
    status = lex_decode_int(lex_get(line, "value"), -9999, 9999, &value);
    if (status != ST_OK) {
      return status;
    }
    Entry created;
    status = ops_add(engine, value, &created);
    if (status != ST_OK) {
      return status;
    }
    printf("OK ADD id=%" PRId64 " value=%" PRId64 " count=%d\n",
           created.ident, created.value, engine->registry.count);
    return ST_OK;
  }
  if (strcmp(line->command, "step") == 0) {
    const char *allowed[] = {"n"};
    StatusCode status = lex_require_params(line, allowed, 1, NULL, 0);
    if (status != ST_OK) {
      return status;
    }
    int64_t n = 1;
    status = lex_optional_int(line, "n", 1, 8, 1, &n);
    if (status != ST_OK) {
      return status;
    }
    StepReport report;
    status = ops_step(engine, n, &report);
    if (status != ST_OK) {
      return status;
    }
    printf("OK STEP n=%" PRId64 " pass=%" PRId64 " count=%" PRId64
           " match=%" PRId64 " sum=%" PRId64 "\n",
           report.n, report.passes, report.count, report.matched, report.sum);
    return ST_OK;
  }
  if (strcmp(line->command, "undo") == 0) {
    const char *allowed[] = {"n"};
    StatusCode status = lex_require_params(line, allowed, 1, NULL, 0);
    if (status != ST_OK) {
      return status;
    }
    int64_t n = 1;
    status = lex_optional_int(line, "n", 1, 8, 1, &n);
    if (status != ST_OK) {
      return status;
    }
    UndoReport report;
    status = ops_undo(engine, n, &report);
    if (status != ST_OK) {
      return status;
    }
    printf("OK UNDO n=%" PRId64 " count=%" PRId64 " pass=%" PRId64
           " revision=%" PRId64 "\n",
           report.n, report.count, report.passes, report.revision);
    return ST_OK;
  }
  if (strcmp(line->command, "filter") == 0) {
    return handle_filter(engine, line);
  }
  if (strcmp(line->command, "report") == 0) {
    return handle_report(engine, line);
  }
  return ST_SYNTAX;
}

int main(void)
{
  Engine *engine = (Engine *)calloc(1, sizeof(Engine));
  if (engine == NULL) {
    return 0;
  }
  char raw[MAX_LINE + 2];
  while (fgets(raw, sizeof(raw), stdin) != NULL) {
    bool blank = false;
    ParsedLine line;
    StatusCode status = lex_parse_line(raw, &blank, &line);
    if (status != ST_OK) {
      printf("ERR %s\n", st_code(status));
      continue;
    }
    if (blank) {
      continue;
    }
    bool stop = false;
    status = handle_command(engine, &line, &stop);
    if (status != ST_OK) {
      printf("ERR %s\n", st_code(status));
    }
    if (stop) {
      break;
    }
  }
  free(engine);
  return 0;
}

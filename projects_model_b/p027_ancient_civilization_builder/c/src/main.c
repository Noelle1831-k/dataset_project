#include "common.h"

typedef struct {
  State state;
  Registry registry;
  OpsContext ctx;
  Journal journal;
  bool initialized;
} Cli;

typedef StatusCode (*Handler)(Cli *cli, const ParsedLine *line, CmdResult *result);

typedef struct {
  const char *verb;
  const char *const *allowed;
  int nallowed;
  const char *const *required;
  int nrequired;
  Handler handler;
} CommandSpec;

static const char *const kInitAllowed[] = {"era", "food", "wood", "stone", "gold"};
static const char *const kBuildAllowed[] = {"id", "type"};
static const char *const kBuildRequired[] = {"id", "type"};
static const char *const kIdAllowed[] = {"id"};
static const char *const kIdRequired[] = {"id"};
static const char *const kTickAllowed[] = {"n"};
static const char *const kQueryAllowed[] = {"type", "min_level", "sort", "order", "k", "mode"};

static StatusCode cmd_init(Cli *cli, const ParsedLine *line, CmdResult *result);
static StatusCode cmd_build(Cli *cli, const ParsedLine *line, CmdResult *result);
static StatusCode cmd_upgrade(Cli *cli, const ParsedLine *line, CmdResult *result);
static StatusCode cmd_demolish(Cli *cli, const ParsedLine *line, CmdResult *result);
static StatusCode cmd_tick(Cli *cli, const ParsedLine *line, CmdResult *result);
static StatusCode cmd_rollback(Cli *cli, const ParsedLine *line, CmdResult *result);
static StatusCode cmd_query(Cli *cli, const ParsedLine *line, CmdResult *result);

static const CommandSpec kCommands[] = {
    {"INIT", kInitAllowed, 5, NULL, 0, cmd_init},
    {"BUILD", kBuildAllowed, 2, kBuildRequired, 2, cmd_build},
    {"UPGRADE", kIdAllowed, 1, kIdRequired, 1, cmd_upgrade},
    {"DEMOLISH", kIdAllowed, 1, kIdRequired, 1, cmd_demolish},
    {"TICK", kTickAllowed, 1, NULL, 0, cmd_tick},
    {"ROLLBACK", kTickAllowed, 1, NULL, 0, cmd_rollback},
    {"QUERY", kQueryAllowed, 6, NULL, 0, cmd_query},
};

static const char *status_text(StatusCode status) {
  switch (status) {
    case ST_BAD_ARG:
      return "ARG";
    case ST_NOT_FOUND:
      return "NOT_FOUND";
    case ST_EMPTY:
      return "EMPTY";
    case ST_RANGE:
      return "RANGE";
    case ST_SYNTAX:
      return "SYNTAX";
    case ST_TYPE:
      return "TYPE";
    case ST_ALREADY:
      return "ALREADY_EXISTS";
    case ST_INSUFFICIENT:
      return "INSUFFICIENT";
    case ST_NOT_INIT:
      return "NOT_INIT";
    default:
      return "INTERNAL";
  }
}

static void result_add(CmdResult *result, const char *text) {
  if (result->nlines >= MAX_RESULT_LINES) {
    return;
  }
  snprintf(result->lines[result->nlines], MAX_LINE, "%s", text);
  result->nlines++;
}

static void result_error(CmdResult *result, StatusCode status) {
  result->nlines = 0;
  snprintf(result->lines[0], MAX_LINE, "ERR %s", status_text(status));
  result->nlines = 1;
}

static const CommandSpec *find_spec(const char *verb) {
  int total = (int)(sizeof(kCommands) / sizeof(kCommands[0]));
  for (int i = 0; i < total; i++) {
    if (strcmp(kCommands[i].verb, verb) == 0) {
      return &kCommands[i];
    }
  }
  return NULL;
}

static StatusCode cmd_init(Cli *cli, const ParsedLine *line, CmdResult *result) {
  const char *era_text = lex_has_field(line, "era") ? lex_field(line, "era") : "1";
  int64_t era_value = 1;
  StatusCode status = lex_parse_int(era_text, 1, 3, &era_value);
  if (status != ST_OK) {
    return status;
  }
  const char *keys[4] = {"food", "wood", "stone", "gold"};
  const char *defaults[4] = {"120", "80", "60", "40"};
  int64_t parsed[4] = {0, 0, 0, 0};
  for (int i = 0; i < 4; i++) {
    const char *text = lex_has_field(line, keys[i]) ? lex_field(line, keys[i]) : defaults[i];
    status = lex_parse_int(text, 0, RES_CAP, &parsed[i]);
    if (status != ST_OK) {
      return status;
    }
  }
  Resources res;
  res.food = parsed[0];
  res.wood = parsed[1];
  res.stone = parsed[2];
  res.gold = parsed[3];
  dom_new_state(&cli->state, (int)era_value, res);
  reg_init(&cli->registry);
  jrn_clear(&cli->journal);
  cli->initialized = true;
  char tail[MAX_LINE];
  ops_resource_tail(&cli->state, tail, sizeof(tail));
  char text[MAX_LINE];
  snprintf(text, sizeof(text), "INIT turn=0 era=%s %s", dom_era_name((int)era_value), tail);
  result_add(result, text);
  return ST_OK;
}

static StatusCode begin_mutation(Cli *cli, const char *label) {
  if (!cli->initialized) {
    return ST_NOT_INIT;
  }
  return jrn_record(&cli->journal, label, &cli->state, &cli->registry);
}

static StatusCode cmd_build(Cli *cli, const ParsedLine *line, CmdResult *result) {
  char id[MAX_ID_LEN + 4];
  StatusCode status = lex_parse_ident(lex_field(line, "id"), id, sizeof(id));
  if (status != ST_OK) {
    return status;
  }
  const char *type = lex_field(line, "type");
  if (!dom_is_type(type)) {
    return ST_BAD_ARG;
  }
  char label[40];
  snprintf(label, sizeof(label), "build:%s", id);
  status = begin_mutation(cli, label);
  if (status != ST_OK) {
    return status;
  }
  char text[MAX_LINE];
  status = ops_build(&cli->ctx, id, type, text, sizeof(text));
  if (status != ST_OK) {
    jrn_drop_last(&cli->journal);
    return status;
  }
  result_add(result, text);
  return ST_OK;
}

static StatusCode cmd_upgrade(Cli *cli, const ParsedLine *line, CmdResult *result) {
  char id[MAX_ID_LEN + 4];
  StatusCode status = lex_parse_ident(lex_field(line, "id"), id, sizeof(id));
  if (status != ST_OK) {
    return status;
  }
  char label[40];
  snprintf(label, sizeof(label), "upgrade:%s", id);
  status = begin_mutation(cli, label);
  if (status != ST_OK) {
    return status;
  }
  char text[MAX_LINE];
  status = ops_upgrade(&cli->ctx, id, text, sizeof(text));
  if (status != ST_OK) {
    jrn_drop_last(&cli->journal);
    return status;
  }
  result_add(result, text);
  return ST_OK;
}

static StatusCode cmd_demolish(Cli *cli, const ParsedLine *line, CmdResult *result) {
  char id[MAX_ID_LEN + 4];
  StatusCode status = lex_parse_ident(lex_field(line, "id"), id, sizeof(id));
  if (status != ST_OK) {
    return status;
  }
  char label[40];
  snprintf(label, sizeof(label), "demolish:%s", id);
  status = begin_mutation(cli, label);
  if (status != ST_OK) {
    return status;
  }
  char text[MAX_LINE];
  status = ops_demolish(&cli->ctx, id, text, sizeof(text));
  if (status != ST_OK) {
    jrn_drop_last(&cli->journal);
    return status;
  }
  result_add(result, text);
  return ST_OK;
}

static StatusCode cmd_tick(Cli *cli, const ParsedLine *line, CmdResult *result) {
  const char *text = lex_has_field(line, "n") ? lex_field(line, "n") : "1";
  int64_t turns = 1;
  StatusCode status = lex_parse_int(text, 1, 200, &turns);
  if (status != ST_OK) {
    return status;
  }
  char label[40];
  snprintf(label, sizeof(label), "tick:%d", (int)turns);
  status = begin_mutation(cli, label);
  if (status != ST_OK) {
    return status;
  }
  int produced = 0;
  status = ops_tick(&cli->ctx, (int)turns, result->lines, &produced);
  if (status != ST_OK) {
    jrn_drop_last(&cli->journal);
    return status;
  }
  result->nlines = produced;
  return ST_OK;
}

static StatusCode cmd_rollback(Cli *cli, const ParsedLine *line, CmdResult *result) {
  const char *text = lex_has_field(line, "n") ? lex_field(line, "n") : "1";
  int64_t count = 1;
  StatusCode status = lex_parse_int(text, 1, 64, &count);
  if (status != ST_OK) {
    return status;
  }
  if (!cli->initialized) {
    return ST_NOT_INIT;
  }
  Snapshot snapshot;
  status = jrn_rollback(&cli->journal, (int)count, &snapshot);
  if (status != ST_OK) {
    return status;
  }
  cli->state = snapshot.state;
  reg_replace(&cli->registry, snapshot.items, snapshot.n_items);
  snprintf(result->lines[0], MAX_LINE,
           "ROLLBACK restored=%d label=%s turn=%" PRId64 " structures=%d", (int)count,
           snapshot.label, cli->state.turn, snapshot.n_items);
  result->nlines = 1;
  return ST_OK;
}

static StatusCode cmd_query(Cli *cli, const ParsedLine *line, CmdResult *result) {
  if (!cli->initialized) {
    return ST_NOT_INIT;
  }
  const char *mode = lex_has_field(line, "mode") ? lex_field(line, "mode") : "list";
  if (strcmp(mode, "report") == 0) {
    int produced = 0;
    StatusCode status = met_report(&cli->state, &cli->registry, result->lines, &produced);
    result->nlines = produced;
    return status;
  }
  if (strcmp(mode, "list") != 0) {
    return ST_BAD_ARG;
  }
  const char *type = NULL;
  if (lex_has_field(line, "type")) {
    type = lex_field(line, "type");
    if (!dom_is_type(type)) {
      return ST_BAD_ARG;
    }
  }
  int min_value = 0;
  const int *min_ptr = NULL;
  if (lex_has_field(line, "min_level")) {
    int64_t parsed = 0;
    StatusCode status = lex_parse_int(lex_field(line, "min_level"), 1, MAX_LEVEL, &parsed);
    if (status != ST_OK) {
      return status;
    }
    min_value = (int)parsed;
    min_ptr = &min_value;
  }
  const char *sort_key = lex_has_field(line, "sort") ? lex_field(line, "sort") : "id";
  if (!srch_valid_key(sort_key)) {
    return ST_BAD_ARG;
  }
  const char *order = lex_has_field(line, "order") ? lex_field(line, "order") : "asc";
  if (!srch_valid_order(order)) {
    return ST_BAD_ARG;
  }
  int k = 0;
  if (lex_has_field(line, "k")) {
    int64_t parsed = 0;
    StatusCode status = lex_parse_int(lex_field(line, "k"), 1, 64, &parsed);
    if (status != ST_OK) {
      return status;
    }
    k = (int)parsed;
  }
  Structure items[MAX_STRUCTURES];
  int count = 0;
  srch_filter(&cli->registry, type, min_ptr, items, &count);
  srch_sort(items, count, sort_key, order, cli->state.era);
  count = srch_top(items, count, k);
  char header[MAX_LINE];
  snprintf(header, sizeof(header), "QUERY count=%d total=%d", count, reg_count(&cli->registry));
  result_add(result, header);
  for (int i = 0; i < count; i++) {
    srch_row(&items[i], cli->state.era, result->lines[result->nlines], MAX_LINE);
    result->nlines++;
  }
  return ST_OK;
}

static void cli_handle(Cli *cli, const char *raw, CmdResult *result) {
  char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
  int ntok = 0;
  result->nlines = 0;
  result->stop = false;
  if (lex_tokenize(raw, tokens, &ntok) != ST_OK) {
    result_error(result, ST_SYNTAX);
    return;
  }
  if (ntok == 0) {
    return;
  }
  size_t verb_len = strlen(tokens[0]);
  if (verb_len > 8 || strchr(tokens[0], '=') != NULL) {
    result_error(result, ST_SYNTAX);
    return;
  }
  char verb[12];
  for (size_t i = 0; i <= verb_len; i++) {
    char ch = tokens[0][i];
    if (ch >= 'a' && ch <= 'z') {
      ch = (char)(ch - 32);
    }
    verb[i] = ch;
  }
  if (strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0) {
    result->stop = true;
    return;
  }
  const CommandSpec *spec = find_spec(verb);
  if (spec == NULL) {
    result_error(result, ST_SYNTAX);
    return;
  }
  ParsedLine line;
  StatusCode status =
      lex_parse_line(raw, spec->allowed, spec->nallowed, spec->required, spec->nrequired, &line);
  if (status != ST_OK) {
    result_error(result, status);
    return;
  }
  status = spec->handler(cli, &line, result);
  if (status != ST_OK) {
    result_error(result, status);
  }
}

int main(void) {
  static Cli cli;
  static CmdResult result;
  memset(&cli, 0, sizeof(cli));
  cli.ctx.state = &cli.state;
  cli.ctx.registry = &cli.registry;
  reg_init(&cli.registry);
  if (jrn_init(&cli.journal, 64) != ST_OK) {
    return 0;
  }
  char raw[512];
  while (fgets(raw, sizeof(raw), stdin) != NULL) {
    cli_handle(&cli, raw, &result);
    for (int i = 0; i < result.nlines; i++) {
      fputs(result.lines[i], stdout);
      fputc('\n', stdout);
    }
    if (result.stop) {
      break;
    }
  }
  jrn_free(&cli.journal);
  return 0;
}

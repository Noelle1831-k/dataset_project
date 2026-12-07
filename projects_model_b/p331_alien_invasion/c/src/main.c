#include "common.h"

static const char *INIT_KEYS[] = {"base", "difficulty"};
static const char *DEPLOY_KEYS[] = {"sector", "type", "power"};
static const char *STRIKE_KEYS[] = {"id", "weapon"};
static const char *ROLLBACK_KEYS[] = {"steps"};
static const char *FILTER_KEYS[] = {"sector", "type", "status", "min_power", "max_power", "top"};

static int emit_error(const char *error) {
  printf("%s\n", error);
  return 0;
}

static int deploy_command(Engine *engine, const Command *cmd) {
  const char *sector_raw, *type, *power_raw;
  char error[80];
  if (!lex_require(cmd, "sector", &sector_raw, error)) return emit_error(error);
  if (!lex_require(cmd, "type", &type, error)) return emit_error(error);
  if (!lex_require(cmd, "power", &power_raw, error)) return emit_error(error);
  bool sector_ok = false;
  char sector = dom_sector(sector_raw, &sector_ok);
  if (!sector_ok || !dom_valid_type(type)) {
    printf("ERR BAD_ARG key=%s\n", sector_ok ? "type" : "sector"); return 0;
  }
  int64_t power;
  if (!lex_parse_int(power_raw, "power", 1, 999, &power, error)) return emit_error(error);
  OpsResult result = ops_deploy(engine, sector, type, power);
  if (!result.ok) return emit_error(result.error);
  printf("OK DEPLOY id=%d sector=%c type=%s power=%" PRId64 " hp=%" PRId64
    " max_hp=%" PRId64 " revision=%d\n", result.alien->id, sector, type, power,
    result.alien->max_hp, result.alien->max_hp, result.revision);
  return 0;
}

static int strike_command(Engine *engine, const Command *cmd) {
  const char *id_raw, *weapon;
  char error[80];
  if (!lex_require(cmd, "id", &id_raw, error)) return emit_error(error);
  if (!lex_require(cmd, "weapon", &weapon, error)) return emit_error(error);
  int64_t id;
  if (!lex_parse_int(id_raw, "id", 1, INT_MAX, &id, error)) return emit_error(error);
  if (!dom_valid_weapon(weapon)) return emit_error("ERR BAD_ARG key=weapon");
  OpsResult result = ops_strike(engine, (int)id, weapon);
  if (!result.ok) return emit_error(result.error);
  Alien *alien = result.alien;
  printf("OK STRIKE id=%" PRId64 " weapon=%s damage=%" PRId64 " hp=%" PRId64
    " status=%s score_gain=%" PRId64 " total_score=%" PRId64 " revision=%d\n",
    id, weapon, result.damage, alien->hp, alien->status, result.gain,
    result.total, result.revision);
  return 0;
}

static int filter_command(Engine *engine, const Command *cmd) {
  FilterSpec spec;
  memset(&spec, 0, sizeof(spec));
  spec.min_power = 0; spec.max_power = 999; spec.top = 10;
  const char *value = lex_find(cmd, "sector");
  if (value) {
    bool ok = false;
    spec.sector = dom_sector(value, &ok);
    if (!ok) return emit_error("ERR BAD_ARG key=sector");
    spec.has_sector = true;
  }
  value = lex_find(cmd, "type");
  if (value) {
    if (!dom_valid_type(value)) return emit_error("ERR BAD_ARG key=type");
    snprintf(spec.type, sizeof(spec.type), "%s", value); spec.has_type = true;
  }
  value = lex_find(cmd, "status");
  if (value) {
    if (strcmp(value, "active") != 0 && strcmp(value, "down") != 0)
      return emit_error("ERR BAD_ARG key=status");
    snprintf(spec.status, sizeof(spec.status), "%s", value); spec.has_status = true;
  }
  char error[80];
  int64_t low, high, top;
  if (!lex_parse_int(lex_find(cmd, "min_power") ? lex_find(cmd, "min_power") : "0",
      "min_power", 0, 999, &low, error)) return emit_error(error);
  if (!lex_parse_int(lex_find(cmd, "max_power") ? lex_find(cmd, "max_power") : "999",
      "max_power", 0, 999, &high, error)) return emit_error(error);
  if (!lex_parse_int(lex_find(cmd, "top") ? lex_find(cmd, "top") : "10",
      "top", 1, 100, &top, error)) return emit_error(error);
  if (low > high) return emit_error("ERR BAD_ARG key=min_power");
  spec.min_power = (int)low; spec.max_power = (int)high; spec.top = (int)top;
  ScanResult result;
  srch_top(&engine->state.registry, &spec, &result);
  printf("FILTER matched=%d shown=%d\n", result.matched, result.chosen_count);
  for (int i = 0; i < result.chosen_count; i++) {
    Alien *alien = result.chosen[i];
    printf("CONTACT id=%d sector=%c type=%s power=%" PRId64 " hp=%" PRId64
      " status=%s\n", alien->id, alien->sector, alien->type, alien->power,
      alien->hp, alien->status);
  }
  return 0;
}

static int dispatch(Engine *engine, Command *cmd) {
  const char *const *allowed = NULL;
  int count = 0, known = 1;
  if (strcmp(cmd->cmd, "INIT") == 0) { allowed = INIT_KEYS; count = 2; }
  else if (strcmp(cmd->cmd, "DEPLOY") == 0) { allowed = DEPLOY_KEYS; count = 3; }
  else if (strcmp(cmd->cmd, "STRIKE") == 0) { allowed = STRIKE_KEYS; count = 2; }
  else if (strcmp(cmd->cmd, "ROLLBACK") == 0) { allowed = ROLLBACK_KEYS; count = 1; }
  else if (strcmp(cmd->cmd, "FILTER") == 0) { allowed = FILTER_KEYS; count = 6; }
  else if (strcmp(cmd->cmd, "REPORT") != 0 && strcmp(cmd->cmd, "EXIT") != 0) known = 0;
  if (!known) return emit_error("ERR UNKNOWN_CMD");
  char error[80];
  if (!lex_check_keys(cmd, allowed, count, error)) return emit_error(error);
  if (strcmp(cmd->cmd, "EXIT") == 0) {
    printf("OK EXIT revision=%d\n", engine->state.revision); return 1;
  }
  if (strcmp(cmd->cmd, "INIT") == 0) {
    const char *base;
    if (!lex_require(cmd, "base", &base, error)) return emit_error(error);
    int64_t difficulty;
    const char *raw = lex_find(cmd, "difficulty");
    if (!lex_parse_int(raw ? raw : "", "difficulty", 1, 5, &difficulty, error))
      return emit_error(error);
    char lower[MAX_BASE + 1];
    size_t len = strlen(base);
    bool valid = len >= 1 && len <= MAX_BASE;
    for (size_t i = 0; i < len; i++) {
      char ch = (char)tolower((unsigned char)base[i]);
      lower[i] = ch;
      if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_')) valid = false;
    }
    lower[len] = '\0';
    if (!valid) return emit_error("ERR BAD_ARG key=base");
    ops_initialize(engine, lower, (int)difficulty);
    printf("OK INIT base=%s difficulty=%" PRId64 " revision=0\n", lower, difficulty);
    return 0;
  }
  if (!engine->state.initialized) return emit_error("ERR NO_INIT");
  if (strcmp(cmd->cmd, "DEPLOY") == 0) return deploy_command(engine, cmd);
  if (strcmp(cmd->cmd, "STRIKE") == 0) return strike_command(engine, cmd);
  if (strcmp(cmd->cmd, "ROLLBACK") == 0) {
    int64_t steps;
    const char *raw = lex_find(cmd, "steps");
    if (!lex_parse_int(raw ? raw : "", "steps", 1, 10000, &steps, error)) return emit_error(error);
    RollbackResult result = ops_rollback(engine, (int)steps);
    if (!result.ok) return emit_error(result.error);
    printf("OK ROLLBACK steps=%" PRId64 " revision=%d active=%d total=%d score=%" PRId64 "\n",
      steps, result.revision, result.active, result.total, result.score);
    return 0;
  }
  if (strcmp(cmd->cmd, "FILTER") == 0) return filter_command(engine, cmd);
  met_report(&engine->state);
  return 0;
}

int main(void) {
  Engine *engine = (Engine *)calloc(1, sizeof(Engine));
  if (!engine) return 1;
  char line[MAX_LINE];
  while (fgets(line, sizeof(line), stdin)) {
    Command cmd;
    char error[80];
    int status = lex_tokenize(line, &cmd, error);
    if (status == 0) continue;
    if (status < 0) { printf("%s\n", error); continue; }
    if (dispatch(engine, &cmd)) break;
  }
  free(engine);
  return 0;
}

#include "common.h"

static const char *const KIND_NAMES[4] = {"FARM", "MINE", "BARRACKS", "WALL"};
static const char *const UNIT_NAMES[3] = {"SPEAR", "ARCHER", "KNIGHT"};
static const char *const TERRAIN_NAMES[4] = {"PLAIN", "FOREST", "HILL", "FORTRESS"};

static char **new_list(int capacity) {
  return (char **)calloc((size_t)capacity, sizeof(char *));
}

static int same_upper(const char *left, const char *right) {
  size_t width = strlen(left);
  if (width != strlen(right)) return 0;
  for (size_t index = 0; index < width; index++) {
    if (toupper((unsigned char)left[index]) != toupper((unsigned char)right[index])) return 0;
  }
  return 1;
}

static void add_line(char **lines, int *count, const char *text) {
  size_t width = strlen(text);
  lines[*count] = (char *)malloc(width + 1);
  if (lines[*count] != NULL) strcpy(lines[*count], text);
  (*count)++;
}

static Kingdom *active_kingdom(Registry *reg, const char *name) {
  Kingdom *kingdom = reg_find(reg, name);
  if (kingdom == NULL) {
    lex_set_error("NOT_FOUND");
    return NULL;
  }
  if (strcmp(kingdom->status, "FALLEN") == 0) {
    lex_set_error("FALLEN");
    return NULL;
  }
  return kingdom;
}

static int charge(Kingdom *kingdom, int64_t gold, int64_t wood, int64_t stone) {
  if (kingdom->gold < gold) { lex_set_error("GOLD"); return ST_BAD_ARG; }
  if (kingdom->wood < wood) { lex_set_error("WOOD"); return ST_BAD_ARG; }
  if (kingdom->stone < stone) { lex_set_error("STONE"); return ST_BAD_ARG; }
  return ST_OK;
}

static void settle(Kingdom *kingdom) {
  if (dom_troops(kingdom) == 0 && kingdom->walls == 0) {
    snprintf(kingdom->status, sizeof(kingdom->status), "FALLEN");
  }
}

int ops_init(Registry *reg, Journal *journal, const Tokens *tokens, char ***lines, int *count) {
  (void)lines;
  (void)count;
  if (lex_require_args(tokens, 4) != ST_OK) return ST_BAD_ARG;
  char name[BK_NAME_LEN + 1];
  int64_t gold, wood, stone;
  if (lex_name(tokens->items[0], name) != ST_OK) return ST_BAD_ARG;
  if (lex_int(tokens->items[1], 0, BK_RESOURCE_CAP, &gold) != ST_OK) return ST_BAD_ARG;
  if (lex_int(tokens->items[2], 0, BK_RESOURCE_CAP, &wood) != ST_OK) return ST_BAD_ARG;
  if (lex_int(tokens->items[3], 0, BK_RESOURCE_CAP, &stone) != ST_OK) return ST_BAD_ARG;
  if (reg_find(reg, name) != NULL) { lex_set_error("EXISTS"); return ST_BAD_ARG; }
  jrn_capture(journal, reg);
  Kingdom fresh = dom_make(name, gold, wood, stone);
  reg_insert(reg, &fresh);
  reg->tick++;
  char buffer[160];
  snprintf(buffer, sizeof(buffer), "OK INIT %s tick=%" PRId64, name, reg->tick);
  *lines = new_list(1);
  add_line(*lines, count, buffer);
  return ST_OK;
}

int ops_build(Registry *reg, Journal *journal, const Tokens *tokens, char ***lines, int *count) {
  (void)lines;
  (void)count;
  if (lex_require_args(tokens, 3) != ST_OK) return ST_BAD_ARG;
  char name[BK_NAME_LEN + 1], kind[16];
  int64_t amount;
  if (lex_name(tokens->items[0], name) != ST_OK) return ST_BAD_ARG;
  if (lex_choice(tokens->items[1], KIND_NAMES, 4, kind) != ST_OK) { lex_set_error("KIND"); return ST_BAD_ARG; }
  if (lex_int(tokens->items[2], 1, BK_BUILD_LIMIT, &amount) != ST_OK) return ST_BAD_ARG;
  Kingdom *kingdom = active_kingdom(reg, name);
  if (kingdom == NULL) return ST_BAD_ARG;
  int64_t *field = strcmp(kind, "FARM") == 0 ? &kingdom->farms : strcmp(kind, "MINE") == 0 ? &kingdom->mines :
                   strcmp(kind, "BARRACKS") == 0 ? &kingdom->barracks : &kingdom->walls;
  if (*field + amount > BK_BUILD_CAP) { lex_set_error("LIMIT"); return ST_BAD_ARG; }
  int64_t gold, wood, stone;
  dom_build_cost(kind, amount, &gold, &wood, &stone);
  if (charge(kingdom, gold, wood, stone) != ST_OK) return ST_BAD_ARG;
  jrn_capture(journal, reg);
  *field += amount;
  kingdom->gold -= gold;
  kingdom->wood -= wood;
  kingdom->stone -= stone;
  reg->tick++;
  char buffer[192];
  snprintf(buffer, sizeof(buffer), "OK BUILD %s %s %" PRId64 " tick=%" PRId64, name, kind, amount, reg->tick);
  *lines = new_list(1);
  add_line(*lines, count, buffer);
  return ST_OK;
}

int ops_recruit(Registry *reg, Journal *journal, const Tokens *tokens, char ***lines, int *count) {
  (void)lines;
  (void)count;
  if (lex_require_args(tokens, 3) != ST_OK) return ST_BAD_ARG;
  char name[BK_NAME_LEN + 1], unit[16];
  int64_t amount;
  if (lex_name(tokens->items[0], name) != ST_OK) return ST_BAD_ARG;
  if (lex_choice(tokens->items[1], UNIT_NAMES, 3, unit) != ST_OK) { lex_set_error("UNIT"); return ST_BAD_ARG; }
  if (lex_int(tokens->items[2], 1, BK_RECRUIT_LIMIT, &amount) != ST_OK) return ST_BAD_ARG;
  Kingdom *kingdom = active_kingdom(reg, name);
  if (kingdom == NULL) return ST_BAD_ARG;
  int64_t *field = strcmp(unit, "SPEAR") == 0 ? &kingdom->spear : strcmp(unit, "ARCHER") == 0 ? &kingdom->archer : &kingdom->knight;
  if (*field + amount > BK_UNIT_CAP) { lex_set_error("LIMIT"); return ST_BAD_ARG; }
  int64_t gold, wood, stone;
  dom_recruit_cost(unit, amount, &gold, &wood, &stone);
  if (charge(kingdom, gold, wood, stone) != ST_OK) return ST_BAD_ARG;
  jrn_capture(journal, reg);
  *field += amount;
  kingdom->gold -= gold;
  kingdom->wood -= wood;
  kingdom->stone -= stone;
  reg->tick++;
  char buffer[192];
  snprintf(buffer, sizeof(buffer), "OK RECRUIT %s %s %" PRId64 " tick=%" PRId64, name, unit, amount, reg->tick);
  *lines = new_list(1);
  add_line(*lines, count, buffer);
  return ST_OK;
}

static void loot(Kingdom *winner, Kingdom *loser, int64_t shares[3]) {
  int64_t *source[3] = {&loser->gold, &loser->wood, &loser->stone};
  int64_t *target[3] = {&winner->gold, &winner->wood, &winner->stone};
  for (int index = 0; index < 3; index++) {
    int64_t raw = *source[index] * 3000 / 10000;
    int64_t room = BK_RESOURCE_CAP - *target[index];
    int64_t gain = raw < room ? raw : room;
    if (gain < 0) gain = 0;
    *source[index] -= gain;
    *target[index] += gain;
    shares[index] = gain;
  }
}

int ops_raid(Registry *reg, Journal *journal, const Tokens *tokens, char ***lines, int *count) {
  (void)lines;
  (void)count;
  if (lex_require_args(tokens, 3) != ST_OK) return ST_BAD_ARG;
  char atk_name[BK_NAME_LEN + 1], def_name[BK_NAME_LEN + 1], terrain[16];
  if (lex_name(tokens->items[0], atk_name) != ST_OK) return ST_BAD_ARG;
  if (lex_name(tokens->items[1], def_name) != ST_OK) return ST_BAD_ARG;
  if (lex_choice(tokens->items[2], TERRAIN_NAMES, 4, terrain) != ST_OK) { lex_set_error("TERRAIN"); return ST_BAD_ARG; }
  Kingdom *attacker = active_kingdom(reg, atk_name);
  if (attacker == NULL) return ST_BAD_ARG;
  Kingdom *defender = reg_find(reg, def_name);
  if (defender == NULL) { lex_set_error("NOT_FOUND"); return ST_BAD_ARG; }
  if (strcmp(defender->status, "FALLEN") == 0) { lex_set_error("FALLEN"); return ST_BAD_ARG; }
  if (strcmp(atk_name, def_name) == 0) { lex_set_error("SELF_RAID"); return ST_BAD_ARG; }
  if (dom_attack(attacker) == 0) { lex_set_error("NO_TROOPS"); return ST_BAD_ARG; }
  int64_t atk_bp = strcmp(terrain, "PLAIN") == 0 ? 11000 : strcmp(terrain, "FOREST") == 0 ? 9000 : strcmp(terrain, "HILL") == 0 ? 8500 : 7500;
  int64_t def_bp = strcmp(terrain, "PLAIN") == 0 ? 9000 : strcmp(terrain, "FOREST") == 0 ? 11000 : strcmp(terrain, "HILL") == 0 ? 12000 : 13000;
  int64_t atk_str = dom_scaled(dom_attack(attacker), atk_bp);
  int64_t def_str = dom_scaled(dom_defense(defender), def_bp);
  int64_t high = atk_str > def_str ? atk_str : def_str;
  int64_t low = atk_str < def_str ? atk_str : def_str;
  int64_t closeness = high == 0 ? 0 : low * 10000 / high;
  bool win = atk_str > def_str;
  int64_t winner_loss = 1000 + closeness * 2000 / 10000;
  int64_t loser_loss = 2500 + closeness * 3000 / 10000;
  int64_t atk_before = dom_troops(attacker), def_before = dom_troops(defender);
  jrn_capture(journal, reg);
  int64_t shares[3] = {0, 0, 0};
  if (win) {
    dom_losses(attacker, winner_loss);
    dom_losses(defender, loser_loss);
    attacker->raids_won++;
    defender->raids_lost++;
    loot(attacker, defender, shares);
  } else {
    dom_losses(attacker, loser_loss);
    dom_losses(defender, winner_loss);
    defender->raids_won++;
    attacker->raids_lost++;
  }
  settle(attacker);
  settle(defender);
  reg->tick++;
  int64_t atk_loss = atk_before - dom_troops(attacker);
  int64_t def_loss = def_before - dom_troops(defender);
  char buffer[512];
  snprintf(buffer, sizeof(buffer),
           "OK RAID %s %s outcome=%s terrain=%s atk_str=%" PRId64 " def_str=%" PRId64
           " loot=%" PRId64 "/%" PRId64 "/%" PRId64 " atk_loss=%" PRId64 " def_loss=%" PRId64
           " tick=%" PRId64, atk_name, def_name, win ? "WIN" : "LOSS", terrain,
           atk_str, def_str, shares[0], shares[1], shares[2], atk_loss, def_loss, reg->tick);
  *lines = new_list(1);
  add_line(*lines, count, buffer);
  return ST_OK;
}

int ops_rollback(Registry *reg, Journal *journal, const Tokens *tokens, char ***lines, int *count) {
  (void)lines;
  (void)count;
  if (lex_require_args(tokens, 1) != ST_OK) return ST_BAD_ARG;
  int64_t steps;
  if (lex_int(tokens->items[0], 1, 9999, &steps) != ST_OK) return ST_BAD_ARG;
  int reverted = jrn_rollback(journal, steps, reg);
  if (reverted < 0) return ST_BAD_ARG;
  char buffer[128];
  snprintf(buffer, sizeof(buffer), "OK ROLLBACK reverted=%d tick=%" PRId64, reverted, reg->tick);
  *lines = new_list(1);
  add_line(*lines, count, buffer);
  return ST_OK;
}

int ops_inspect(Registry *reg, const Tokens *tokens, char ***lines, int *count) {
  if (lex_require_args(tokens, 1) != ST_OK) return ST_BAD_ARG;
  if (same_upper(tokens->items[0], "ALL")) {
    Kingdom sorted[BK_MAX_KINGDOMS];
    int total = reg_sorted(reg, sorted);
    *lines = new_list(total + 1);
    for (int index = 0; index < total; index++) {
      char buffer[512];
      met_state(&sorted[index], buffer, sizeof(buffer));
      add_line(*lines, count, buffer);
    }
    char ending[64];
    snprintf(ending, sizeof(ending), "END INSPECT count=%d", total);
    add_line(*lines, count, ending);
    return ST_OK;
  }
  char name[BK_NAME_LEN + 1];
  if (lex_name(tokens->items[0], name) != ST_OK) return ST_BAD_ARG;
  const Kingdom *kingdom = reg_find_const(reg, name);
  if (kingdom == NULL) { lex_set_error("NOT_FOUND"); return ST_BAD_ARG; }
  char buffer[512];
  met_state(kingdom, buffer, sizeof(buffer));
  *lines = new_list(1);
  add_line(*lines, count, buffer);
  return ST_OK;
}

int ops_report(Registry *reg, Journal *journal, const Tokens *tokens, char ***lines, int *count) {
  if (tokens->count < 1) { lex_set_error("ARG_COUNT"); return ST_BAD_ARG; }
  if (same_upper(tokens->items[0], "SUMMARY")) {
    if (lex_require_args(tokens, 1) != ST_OK) return ST_BAD_ARG;
    char buffer[512];
    met_summary(reg, journal, buffer, sizeof(buffer));
    *lines = new_list(1);
    add_line(*lines, count, buffer);
    return ST_OK;
  }
  if (same_upper(tokens->items[0], "LEADERBOARD")) {
    if (lex_require_args(tokens, 2) != ST_OK) return ST_BAD_ARG;
    int64_t limit;
    if (lex_int(tokens->items[1], 1, BK_MAX_RANK, &limit) != ST_OK) return ST_BAD_ARG;
    Kingdom sorted[BK_MAX_KINGDOMS];
    int total = reg_sorted(reg, sorted);
    return srch_leaderboard(sorted, total, limit, lines, count);
  }
  if (same_upper(tokens->items[0], "FILTER")) {
    if (lex_require_args(tokens, 4) != ST_OK) return ST_BAD_ARG;
    Tokens args;
    args.count = 3;
    for (int index = 0; index < 3; index++) {
      snprintf(args.items[index], BK_TOKEN_LEN, "%s", tokens->items[index + 1]);
    }
    Kingdom sorted[BK_MAX_KINGDOMS];
    int total = reg_sorted(reg, sorted);
    return srch_filter(sorted, total, &args, lines, count);
  }
  lex_set_error("SYNTAX");
  return ST_BAD_ARG;
}

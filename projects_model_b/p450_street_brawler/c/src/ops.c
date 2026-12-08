#include "common.h"

static void build_snapshot(Arena *arena, Snapshot *snapshot) {
  snapshot->config = arena->config;
  snapshot->count = reg_all(&arena->registry, snapshot->items);
}

static int commit(Arena *arena) {
  Snapshot snapshot;
  build_snapshot(arena, &snapshot);
  return jrn_commit(&arena->journal, &snapshot);
}

void ops_engine_init(Arena *arena) {
  memset(arena, 0, sizeof(*arena));
  arena->config.rounds = 3;
  arena->config.maxhp = 100;
  arena->config.combo = 2;
  arena->ready = 0;
}

static StatusCode init_command(Arena *arena, const ParsedLine *line) {
  static const char *allowed[] = {"rounds", "maxhp", "combo"};
  StatusCode status = lex_require_keys(line, allowed, 3, NULL, 0);
  int64_t rounds = 0, maxhp = 0, combo = 0;
  if (status != ST_OK) return status;
  if ((status = lex_read_int(line, "rounds", 1, 20, 0, 3, &rounds)) != ST_OK) return status;
  if ((status = lex_read_int(line, "maxhp", 10, 500, 0, 100, &maxhp)) != ST_OK) return status;
  if ((status = lex_read_int(line, "combo", 1, 5, 0, 2, &combo)) != ST_OK) return status;
  arena->config.rounds = (int)rounds;
  arena->config.maxhp = maxhp;
  arena->config.combo = (int)combo;
  reg_reset(&arena->registry);
  arena->ready = 1;
  Snapshot snapshot;
  build_snapshot(arena, &snapshot);
  int revision = jrn_reset(&arena->journal, &snapshot);
  printf("OK INIT rounds=%" PRId64 " maxhp=%" PRId64 " combo=%" PRId64
         " revision=%d\n", rounds, maxhp, combo, revision);
  return ST_OK;
}

static StatusCode spawn_command(Arena *arena, const ParsedLine *line) {
  static const char *allowed[] = {"id", "hp", "atk"};
  static const char *required[] = {"id", "atk"};
  StatusCode status = lex_require_keys(line, allowed, 3, required, 2);
  char id[ID_CAP];
  int64_t attack = 0, hp = 0;
  if (status != ST_OK) return status;
  if ((status = lex_read_text(line, "id", 1, "", id, sizeof(id))) != ST_OK) return status;
  if ((status = lex_validate_id(id)) != ST_OK) return status;
  if ((status = lex_read_int(line, "atk", 1, 100, 1, 0, &attack)) != ST_OK) return status;
  if ((status = lex_read_int(line, "hp", 1, 500, 0, arena->config.maxhp, &hp)) != ST_OK) return status;
  if (reg_find(&arena->registry, id) != NULL) return ST_EXISTS;
  Fighter fighter = dom_create_fighter(id, hp, arena->config.maxhp, attack);
  if (!reg_add(&arena->registry, &fighter)) return ST_RANGE;
  int revision = commit(arena);
  printf("OK SPAWN id=%s hp=%" PRId64 " atk=%" PRId64 " revision=%d\n",
         id, hp, attack, revision);
  return ST_OK;
}

static StatusCode resolve_pair(Arena *arena, const ParsedLine *line,
                               Fighter **attacker, Fighter **target) {
  char attacker_id[ID_CAP], target_id[ID_CAP];
  StatusCode status = lex_read_text(line, "attacker", 1, "", attacker_id, sizeof(attacker_id));
  if (status != ST_OK) return status;
  if ((status = lex_read_text(line, "target", 1, "", target_id, sizeof(target_id))) != ST_OK) return status;
  *attacker = reg_find(&arena->registry, attacker_id);
  *target = reg_find(&arena->registry, target_id);
  if (*attacker == NULL || *target == NULL) return ST_NOT_FOUND;
  if (strcmp(attacker_id, target_id) == 0) return ST_STATE;
  if ((*attacker)->status != 0 || (*target)->status != 0) return ST_STATE;
  return ST_OK;
}

static StatusCode strike_command(Arena *arena, const ParsedLine *line) {
  static const char *allowed[] = {"attacker", "target", "power", "combo"};
  static const char *required[] = {"attacker", "target", "power", "combo"};
  StatusCode status = lex_require_keys(line, allowed, 4, required, 4);
  Fighter *attacker = NULL, *target = NULL;
  int64_t power = 0, combo = 0;
  if (status != ST_OK) return status;
  if ((status = resolve_pair(arena, line, &attacker, &target)) != ST_OK) return status;
  if ((status = lex_read_int(line, "power", 0, 200, 1, 0, &power)) != ST_OK) return status;
  if ((status = lex_read_int(line, "combo", 1, 5, 1, 0, &combo)) != ST_OK) return status;
  int64_t damage = power * (100 + combo * 20) / 100;
  damage /= dom_stance_divisor(target);
  dom_apply_damage(attacker, target, damage);
  attacker->meter += combo * 10;
  if (attacker->meter > 100) attacker->meter = 100;
  const char *loud = combo >= arena->config.combo ? "yes" : "no";
  int revision = commit(arena);
  printf("OK STRIKE attacker=%s target=%s damage=%" PRId64 " hp=%" PRId64
         " combo=%s meter=%" PRId64 " score=%" PRId64 " revision=%d\n",
         attacker->id, target->id, damage, target->hp, loud, attacker->meter,
         attacker->score, revision);
  return ST_OK;
}

static StatusCode guard_command(Arena *arena, const ParsedLine *line) {
  static const char *allowed[] = {"id", "mode"};
  static const char *required[] = {"id", "mode"};
  StatusCode status = lex_require_keys(line, allowed, 2, required, 2);
  char id[ID_CAP], mode[VALUE_CAP];
  if (status != ST_OK) return status;
  if ((status = lex_read_text(line, "id", 1, "", id, sizeof(id))) != ST_OK) return status;
  if ((status = lex_read_text(line, "mode", 1, "", mode, sizeof(mode))) != ST_OK) return status;
  Fighter *fighter = reg_find(&arena->registry, id);
  if (fighter == NULL) return ST_NOT_FOUND;
  if (fighter->status != 0) return ST_STATE;
  if (!dom_valid_guard(mode)) return ST_BAD_ARG;
  fighter->guard = strcmp(mode, "hold") == 0 ? 1 : (strcmp(mode, "dodge") == 0 ? 2 : 0);
  int revision = commit(arena);
  printf("OK GUARD id=%s mode=%s revision=%d\n", id, mode, revision);
  return ST_OK;
}

static StatusCode special_command(Arena *arena, const ParsedLine *line) {
  static const char *allowed[] = {"attacker", "target"};
  static const char *required[] = {"attacker", "target"};
  StatusCode status = lex_require_keys(line, allowed, 2, required, 2);
  Fighter *attacker = NULL, *target = NULL;
  if (status != ST_OK) return status;
  if ((status = resolve_pair(arena, line, &attacker, &target)) != ST_OK) return status;
  if (attacker->meter < 100) return ST_METER;
  int64_t damage = attacker->attack * 3 + 25;
  damage /= dom_stance_divisor(target);
  attacker->meter = 0;
  dom_apply_damage(attacker, target, damage);
  int revision = commit(arena);
  printf("OK SPECIAL attacker=%s target=%s damage=%" PRId64 " hp=%" PRId64
         " meter=0 score=%" PRId64 " revision=%d\n", attacker->id, target->id,
         damage, target->hp, attacker->score, revision);
  return ST_OK;
}

static StatusCode undo_command(Arena *arena, const ParsedLine *line) {
  static const char *allowed[] = {"steps"};
  static const char *required[] = {"steps"};
  StatusCode status = lex_require_keys(line, allowed, 1, required, 1);
  int64_t steps = 0;
  Snapshot restored;
  if (status != ST_OK) return status;
  if ((status = lex_read_int(line, "steps", 1, 1599, 1, 0, &steps)) != ST_OK) return status;
  if (!jrn_undo(&arena->journal, (int)steps, &restored)) return ST_RANGE;
  arena->config = restored.config;
  reg_restore(&arena->registry, restored.items, restored.count);
  printf("OK UNDO steps=%" PRId64 " revision=%d fighters=%d\n", steps,
         jrn_revision(&arena->journal), arena->registry.count);
  return ST_OK;
}

StatusCode ops_execute(Arena *arena, const ParsedLine *line) {
  if (strcmp(line->command, "INIT") == 0) return init_command(arena, line);
  if (!arena->ready) return ST_NOT_READY;
  if (strcmp(line->command, "SPAWN") == 0) return spawn_command(arena, line);
  if (strcmp(line->command, "STRIKE") == 0) return strike_command(arena, line);
  if (strcmp(line->command, "GUARD") == 0) return guard_command(arena, line);
  if (strcmp(line->command, "SPECIAL") == 0) return special_command(arena, line);
  if (strcmp(line->command, "REPORT") == 0) return srch_report(arena, line);
  if (strcmp(line->command, "UNDO") == 0) return undo_command(arena, line);
  return ST_UNKNOWN_CMD;
}

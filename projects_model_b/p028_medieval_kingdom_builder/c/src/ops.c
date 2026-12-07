#include "common.h"

static const char *INIT_KEYS[6] = {"gold", "food", "wood", "stone", "pop", "army"};
static const char *TYPE_KEYS[1] = {"type"};
static const char *ID_KEYS[1] = {"id"};
static const char *TURN_KEYS[1] = {"turns"};
static const char *DIPLO_KEYS[2] = {"faction", "stance"};
static const char *MARCH_KEYS[2] = {"faction", "troops"};
static const char *STEP_KEYS[1] = {"steps"};

static StatusCode fail(const char *code) {
  printf("ERR %s\n", code);
  return ST_BAD_ARG;
}

static void emit(Engine *engine, const char *line) {
  char state[512];
  met_format_state(&engine->realm, state, sizeof(state));
  printf("%s %s\n", line, state);
}

static bool only_keys(const ParsedLine *line, const char *const *keys, int count) {
  int index = 0;
  int key_index = 0;
  if (line->npairs != count) {
    return false;
  }
  for (index = 0; index < line->npairs; ++index) {
    bool found = false;
    for (key_index = 0; key_index < count; ++key_index) {
      if (strcmp(line->pairs[index].key, keys[key_index]) == 0) {
        found = true;
        break;
      }
    }
    if (!found) {
      return false;
    }
  }
  return true;
}

static bool ready(Engine *engine) {
  if (!engine->realm.initialized) {
    fail("NO_KINGDOM");
    return false;
  }
  return true;
}

static void close_command(Engine *engine, const char *line) {
  emit(engine, line);
}

void ops_engine_init(Engine *engine) {
  memset(engine, 0, sizeof(*engine));
  engine->realm.next_id = 1;
  jrn_init(&engine->journal);
}

StatusCode ops_handle_init(Engine *engine, const ParsedLine *line) {
  int index = 0;
  int key_index = 0;
  bool known = false;
  int64_t gold = 0;
  int64_t food = 0;
  int64_t wood = 0;
  int64_t stone = 0;
  int64_t pop = 10;
  int64_t army = 0;
  int64_t pools[4];
  const char *error = NULL;
  if (line->npairs < 4) {
    return fail("BAD_ARG");
  }
  for (index = 0; index < line->npairs; ++index) {
    known = false;
    for (key_index = 0; key_index < 6; ++key_index) {
      if (strcmp(line->pairs[index].key, INIT_KEYS[key_index]) == 0) {
        known = true;
        break;
      }
    }
    if (!known) {
      return fail("BAD_ARG");
    }
  }
  if (engine->realm.initialized) {
    return fail("ALREADY_INIT");
  }
  if (!lex_int_arg(line, "gold", &gold, &error)) {
    return fail(error);
  }
  if (!lex_int_arg(line, "food", &food, &error)) {
    return fail(error);
  }
  if (!lex_int_arg(line, "wood", &wood, &error)) {
    return fail(error);
  }
  if (!lex_int_arg(line, "stone", &stone, &error)) {
    return fail(error);
  }
  if (!lex_opt_int_arg(line, "pop", &pop, &error)) {
    return fail(error);
  }
  if (!lex_opt_int_arg(line, "army", &army, &error)) {
    return fail(error);
  }
  pools[0] = gold;
  pools[1] = food;
  pools[2] = wood;
  pools[3] = stone;
  for (index = 0; index < 4; ++index) {
    if (pools[index] < 0 || pools[index] > RESOURCE_CAP) {
      return fail("BAD_VALUE");
    }
  }
  if (pop < 1 || pop > MAX_POP || army < 0 || army > MAX_ARMY) {
    return fail("BAD_VALUE");
  }
  engine->realm.initialized = true;
  engine->realm.gold = gold;
  engine->realm.food = food;
  engine->realm.wood = wood;
  engine->realm.stone = stone;
  engine->realm.pop = pop;
  engine->realm.army = army;
  engine->realm.turn = 0;
  emit(engine, "INIT ok=1");
  return ST_OK;
}

StatusCode ops_handle_build(Engine *engine, const ParsedLine *line) {
  Registry reg;
  int kind = -1;
  Cost cost;
  Structure *item = NULL;
  char text[160];
  if (!only_keys(line, TYPE_KEYS, 1)) {
    return fail("BAD_ARG");
  }
  if (!ready(engine)) {
    return ST_NOT_FOUND;
  }
  kind = dom_type_index(line->pairs[0].value);
  if (kind < 0) {
    return fail("BAD_TYPE");
  }
  reg_init(&reg, &engine->realm);
  if (reg_full(&reg)) {
    return fail("MAX_STRUCTURES");
  }
  cost = dom_build_cost(kind);
  if (!reg_affordable(&reg, cost)) {
    return fail("NO_RESOURCES");
  }
  jrn_record(&engine->journal, &engine->realm);
  reg_pay(&reg, cost);
  item = reg_add(&reg, kind);
  snprintf(text, sizeof(text),
           "BUILD ok=1 id=%" PRId64 " type=%s level=1 cost_gold=%" PRId64
           " cost_wood=%" PRId64 " cost_stone=%" PRId64,
           item->sid, dom_kind_name(kind), cost.gold, cost.wood, cost.stone);
  close_command(engine, text);
  return ST_OK;
}

StatusCode ops_handle_upgrade(Engine *engine, const ParsedLine *line) {
  Registry reg;
  Structure *item = NULL;
  int64_t sid = 0;
  Cost cost;
  const char *error = NULL;
  char text[160];
  if (!only_keys(line, ID_KEYS, 1)) {
    return fail("BAD_ARG");
  }
  if (!ready(engine)) {
    return ST_NOT_FOUND;
  }
  if (!lex_int_arg(line, "id", &sid, &error)) {
    return fail(error);
  }
  reg_init(&reg, &engine->realm);
  item = reg_find(&reg, sid);
  if (item == NULL) {
    return fail("NOT_FOUND");
  }
  if (item->level >= MAX_LEVEL) {
    return fail("MAX_LEVEL");
  }
  cost = dom_upgrade_cost(item->kind, item->level);
  if (!reg_affordable(&reg, cost)) {
    return fail("NO_RESOURCES");
  }
  jrn_record(&engine->journal, &engine->realm);
  reg_pay(&reg, cost);
  item->level += 1;
  snprintf(text, sizeof(text),
           "UPGRADE ok=1 id=%" PRId64 " type=%s level=%" PRId64
           " cost_gold=%" PRId64 " cost_wood=%" PRId64 " cost_stone=%" PRId64,
           item->sid, dom_kind_name(item->kind), item->level, cost.gold, cost.wood,
           cost.stone);
  close_command(engine, text);
  return ST_OK;
}

void ops_advance_one(Engine *engine) {
  Registry reg;
  int64_t farms = 0;
  int64_t markets = 0;
  int64_t castles = 0;
  int64_t barracks = 0;
  int64_t allies = 0;
  int64_t balance = 0;
  reg_init(&reg, &engine->realm);
  farms = reg_level_sum(&reg, 1);
  markets = reg_level_sum(&reg, 2);
  castles = reg_level_sum(&reg, 0);
  barracks = reg_level_sum(&reg, 3);
  allies = dom_ally_count(&engine->realm);
  engine->realm.turn += 1;
  engine->realm.gold =
      dom_clamp(engine->realm.gold + 5 + 8 * markets + 2 * allies, 0, RESOURCE_CAP);
  engine->realm.food = dom_clamp(engine->realm.food + 4 + 6 * farms, 0, RESOURCE_CAP);
  engine->realm.wood = dom_clamp(engine->realm.wood + 2 + 2 * farms, 0, RESOURCE_CAP);
  engine->realm.stone = dom_clamp(engine->realm.stone + 1 + castles, 0, RESOURCE_CAP);
  engine->realm.army = dom_clamp(engine->realm.army + 4 * barracks, 0, MAX_ARMY);
  balance = engine->realm.food - engine->realm.pop / 3;
  if (balance < 0) {
    engine->realm.food = 0;
    engine->realm.pop = dom_clamp(engine->realm.pop - 2, 1, MAX_POP);
    engine->realm.famines += 1;
  } else {
    engine->realm.food = dom_clamp(balance, 0, RESOURCE_CAP);
    if (balance >= 20) {
      engine->realm.pop = dom_clamp(engine->realm.pop + 1, 1, MAX_POP);
    }
  }
}

StatusCode ops_handle_tick(Engine *engine, const ParsedLine *line) {
  int64_t turns = 0;
  int64_t step = 0;
  const char *error = NULL;
  char text[160];
  if (!only_keys(line, TURN_KEYS, 1)) {
    return fail("BAD_ARG");
  }
  if (!ready(engine)) {
    return ST_NOT_FOUND;
  }
  if (!lex_int_arg(line, "turns", &turns, &error)) {
    return fail(error);
  }
  if (turns < 1 || turns > MAX_TURNS) {
    return fail("BAD_VALUE");
  }
  jrn_record(&engine->journal, &engine->realm);
  for (step = 0; step < turns; ++step) {
    ops_advance_one(engine);
  }
  snprintf(text, sizeof(text), "TICK ok=1 turns=%" PRId64 " famine_total=%" PRId64,
           turns, engine->realm.famines);
  close_command(engine, text);
  return ST_OK;
}

StatusCode ops_handle_diplomacy(Engine *engine, const ParsedLine *line) {
  char faction[24];
  int stance = 0;
  int found = -1;
  int index = 0;
  const char *error = NULL;
  char text[160];
  if (!only_keys(line, DIPLO_KEYS, 2)) {
    return fail("BAD_ARG");
  }
  if (!ready(engine)) {
    return ST_NOT_FOUND;
  }
  if (!lex_word_arg(line, "faction", faction, sizeof(faction), &error)) {
    return fail(error);
  }
  if (!dom_stance_index(line->pairs[lex_find(line, "stance")].value, &stance)) {
    return fail("BAD_STANCE");
  }
  for (index = 0; index < engine->realm.ntreaty; ++index) {
    if (strcmp(engine->realm.treaties[index].name, faction) == 0) {
      found = index;
      break;
    }
  }
  if (found >= 0 && engine->realm.treaties[found].stance == stance) {
    return fail("DUPLICATE");
  }
  if (found < 0 && engine->realm.ntreaty >= MAX_TREATIES) {
    return fail("MAX_TREATIES");
  }
  jrn_record(&engine->journal, &engine->realm);
  if (found >= 0) {
    engine->realm.treaties[found].stance = stance;
  } else {
    found = engine->realm.ntreaty;
    strcpy(engine->realm.treaties[found].name, faction);
    engine->realm.treaties[found].stance = stance;
    engine->realm.ntreaty += 1;
  }
  snprintf(text, sizeof(text),
           "DIPLOMACY ok=1 faction=%s stance=%s treaties=%d allies=%" PRId64, faction,
           dom_stance_name(stance), engine->realm.ntreaty,
           dom_ally_count(&engine->realm));
  close_command(engine, text);
  return ST_OK;
}

StatusCode ops_handle_march(Engine *engine, const ParsedLine *line) {
  char faction[24];
  int64_t troops = 0;
  int64_t foe = 0;
  int64_t power = 0;
  int64_t loot = 0;
  int stance = 0;
  int found = -1;
  int index = 0;
  const char *error = NULL;
  const char *result = "win";
  char text[200];
  if (!only_keys(line, MARCH_KEYS, 2)) {
    return fail("BAD_ARG");
  }
  if (!ready(engine)) {
    return ST_NOT_FOUND;
  }
  if (!lex_word_arg(line, "faction", faction, sizeof(faction), &error)) {
    return fail(error);
  }
  if (!lex_int_arg(line, "troops", &troops, &error)) {
    return fail(error);
  }
  if (troops < 1 || troops > MAX_ARMY) {
    return fail("BAD_VALUE");
  }
  for (index = 0; index < engine->realm.ntreaty; ++index) {
    if (strcmp(engine->realm.treaties[index].name, faction) == 0) {
      found = index;
      break;
    }
  }
  stance = found >= 0 ? engine->realm.treaties[found].stance : 0;
  if (stance == 2) {
    return fail("ALLIED");
  }
  if (engine->realm.army < troops) {
    return fail("NO_ARMY");
  }
  jrn_record(&engine->journal, &engine->realm);
  foe = 40 + dom_faction_hash(faction) % 60;
  if (stance == 1) {
    foe -= 15;
  } else {
    foe += 10;
  }
  power = troops * 2 + dom_defense(&engine->realm);
  engine->realm.army -= troops;
  if (power >= foe) {
    loot = 10 + troops / 5;
    engine->realm.gold = dom_clamp(engine->realm.gold + loot, 0, RESOURCE_CAP);
    engine->realm.wins += 1;
    result = "win";
  } else {
    loot = 0;
    engine->realm.army =
        dom_clamp(engine->realm.army - troops / 2, 0, MAX_ARMY);
    engine->realm.gold = dom_clamp(engine->realm.gold - 25, 0, RESOURCE_CAP);
    engine->realm.losses += 1;
    result = "loss";
  }
  snprintf(text, sizeof(text),
           "MARCH ok=1 faction=%s result=%s power=%" PRId64 " foe=%" PRId64
           " troops=%" PRId64 " loot=%" PRId64 " wins=%" PRId64 " losses=%" PRId64,
           faction, result, power, foe, troops, loot, engine->realm.wins,
           engine->realm.losses);
  close_command(engine, text);
  return ST_OK;
}

StatusCode ops_handle_rollback(Engine *engine, const ParsedLine *line) {
  int64_t steps = 0;
  Kingdom restored;
  const char *error = NULL;
  char text[160];
  if (!only_keys(line, STEP_KEYS, 1)) {
    return fail("BAD_ARG");
  }
  if (!ready(engine)) {
    return ST_NOT_FOUND;
  }
  if (!lex_int_arg(line, "steps", &steps, &error)) {
    return fail(error);
  }
  if (steps < 1 || steps > JOURNAL_LIMIT) {
    return fail("BAD_VALUE");
  }
  if (!jrn_restore(&engine->journal, steps, &restored)) {
    return fail("NO_HISTORY");
  }
  engine->realm = restored;
  snprintf(text, sizeof(text), "ROLLBACK ok=1 steps=%" PRId64 " restored=%" PRId64, steps,
           steps);
  close_command(engine, text);
  return ST_OK;
}

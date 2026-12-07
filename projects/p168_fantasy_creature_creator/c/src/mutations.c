#include "app.h"

static const char *PART_CODES[4] = {"OK", "DOMAIN", "INT", "RANGE"};

void cmd_init(World *world, const TokenList *toks) {
  long long capacity = 0;
  long long budget = 0;
  if (toks->count != 3) {
    printf("ERR ARGS\n");
    return;
  }
  if (!parse_uint(toks->tokens[1], &capacity) ||
      !parse_uint(toks->tokens[2], &budget)) {
    printf("ERR INT\n");
    return;
  }
  if (!in_range(capacity, 1, 1000)) {
    printf("ERR RANGE\n");
    return;
  }
  if (!in_range(budget, 0, 100000000LL)) {
    printf("ERR RANGE\n");
    return;
  }
  world_reset(world, (int)capacity, (int)budget);
  printf("OK INIT %lld %lld\n", capacity, budget);
}

void cmd_add(World *world, const TokenList *toks) {
  Creature creature;
  int qualities[4] = {0, 0, 0, 0};
  char name[MAX_NAME];
  if (toks->count != 9) {
    printf("ERR ARGS\n");
    return;
  }
  if (!valid_id(toks->tokens[1])) {
    printf("ERR DOMAIN\n");
    return;
  }
  if (!valid_name(toks->tokens[2])) {
    printf("ERR DOMAIN\n");
    return;
  }
  for (int idx = 0; idx < 4; ++idx) {
    int quality = 0;
    int status = parse_part_checked(toks->tokens[3 + idx], name,
                                    sizeof(name), &quality);
    if (status != PART_OK) {
      printf("ERR %s\n", PART_CODES[status]);
      return;
    }
    qualities[idx] = quality;
  }
  int ci = color_index(toks->tokens[7]);
  if (ci < 0) {
    printf("ERR DOMAIN\n");
    return;
  }
  int pi = pattern_index(toks->tokens[8]);
  if (pi < 0) {
    printf("ERR DOMAIN\n");
    return;
  }
  if (world_find(world, toks->tokens[1]) != NULL) {
    printf("ERR DUP\n");
    return;
  }
  if (world_is_full(world)) {
    printf("ERR FULL\n");
    return;
  }
  memset(&creature, 0, sizeof(creature));
  copy_text(creature.cid, sizeof(creature.cid), toks->tokens[1]);
  copy_text(creature.name, sizeof(creature.name), toks->tokens[2]);
  creature.color = ci;
  creature.pattern = pi;
  for (int i = 0; i < 4; ++i) {
    creature.quality[i] = qualities[i];
  }
  derive(&creature);
  if (world->total_cost + creature.cost > world->budget) {
    printf("ERR BUDGET\n");
    return;
  }
  world_insert(world, &creature);
  HistoryEntry entry;
  memset(&entry, 0, sizeof(entry));
  entry.kind = KIND_ADD;
  copy_text(entry.cid, sizeof(entry.cid), creature.cid);
  history_push(world, &entry);
  printf("OK ADD %s %d\n", creature.cid, creature.cost);
}

void cmd_update(World *world, const TokenList *toks) {
  long long quality = 0;
  if (toks->count != 4) {
    printf("ERR ARGS\n");
    return;
  }
  int slot = slot_index(toks->tokens[2]);
  if (slot < 0) {
    printf("ERR DOMAIN\n");
    return;
  }
  if (!parse_uint(toks->tokens[3], &quality)) {
    printf("ERR INT\n");
    return;
  }
  if (!in_range(quality, 1, 100)) {
    printf("ERR RANGE\n");
    return;
  }
  Creature *creature = world_find(world, toks->tokens[1]);
  if (creature == NULL) {
    printf("ERR NOENT\n");
    return;
  }
  int old_cost = creature->cost;
  int old_quality = creature->quality[slot];
  rewrite_quality(creature, slot, (int)quality);
  int delta = creature->cost - old_cost;
  if (world->total_cost + delta > world->budget) {
    rewrite_quality(creature, slot, old_quality);
    printf("ERR BUDGET\n");
    return;
  }
  world->total_cost += delta;
  HistoryEntry entry;
  memset(&entry, 0, sizeof(entry));
  entry.kind = KIND_UPDATE;
  copy_text(entry.cid, sizeof(entry.cid), creature->cid);
  entry.slot = slot;
  entry.old_quality = old_quality;
  entry.old_cost = old_cost;
  history_push(world, &entry);
  printf("OK UPDATE %s %d %d\n", creature->cid, old_cost, creature->cost);
}

void cmd_delete(World *world, const TokenList *toks) {
  Creature removed;
  if (toks->count != 2) {
    printf("ERR ARGS\n");
    return;
  }
  if (!valid_id(toks->tokens[1])) {
    printf("ERR DOMAIN\n");
    return;
  }
  if (!world_remove(world, toks->tokens[1], &removed)) {
    printf("ERR NOENT\n");
    return;
  }
  HistoryEntry entry;
  memset(&entry, 0, sizeof(entry));
  entry.kind = KIND_DELETE;
  copy_text(entry.cid, sizeof(entry.cid), removed.cid);
  entry.snapshot = removed;
  history_push(world, &entry);
  printf("OK DELETE %s %d\n", removed.cid, removed.cost);
}

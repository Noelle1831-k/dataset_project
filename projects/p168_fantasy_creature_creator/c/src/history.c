#include "app.h"

void history_push(World *world, const HistoryEntry *entry) {
  if (world->history_len < MAX_HISTORY) {
    world->history[world->history_len] = *entry;
    world->history_len += 1;
  }
}

bool undo_one(World *world) {
  HistoryEntry entry;
  Creature dropped;
  if (world->history_len == 0) {
    return false;
  }
  world->history_len -= 1;
  entry = world->history[world->history_len];
  if (entry.kind == KIND_ADD) {
    world_remove(world, entry.cid, &dropped);
    return true;
  }
  if (entry.kind == KIND_UPDATE) {
    Creature *creature = world_find(world, entry.cid);
    if (creature != NULL) {
      int current = creature->cost;
      rewrite_quality(creature, entry.slot, entry.old_quality);
      world->total_cost += creature->cost - current;
    }
    return true;
  }
  if (entry.kind == KIND_DELETE) {
    world_insert(world, &entry.snapshot);
    return true;
  }
  return false;
}

void cmd_undo(World *world, const TokenList *toks) {
  long long n = 0;
  int applied = 0;
  if (toks->count != 2) {
    printf("ERR ARGS\n");
    return;
  }
  if (!parse_uint(toks->tokens[1], &n)) {
    printf("ERR INT\n");
    return;
  }
  if (n > 1000) {
    printf("ERR RANGE\n");
    return;
  }
  while (applied < n) {
    if (!undo_one(world)) {
      break;
    }
    applied += 1;
  }
  printf("OK UNDO %d\n", applied);
}

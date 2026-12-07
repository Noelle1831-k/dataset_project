#include "app.h"

static void cmd_init(World *world, History *log, char *tokens[], int count) {
  if (count != 3) {
    printf("ERR ARGS\n");
    return;
  }
  int sectors = 0;
  if (!parse_positive(tokens[1], &sectors) || sectors > MAX_SECTORS) {
    printf("ERR SECTOR\n");
    return;
  }
  int supply = 0;
  if (!parse_non_negative(tokens[2], &supply) || supply > 100000) {
    printf("ERR SUPPLY\n");
    return;
  }
  world_reset(world, sectors, supply);
  log->count = 0;
  printf("OK INIT %d %d\n", sectors, supply);
}

static int cmp_state_id(const void *a, const void *b) {
  const Unit *left = (const Unit *)a;
  const Unit *right = (const Unit *)b;
  return left->id - right->id;
}

static void cmd_state(const World *world, char *tokens[], int count) {
  (void)tokens;
  if (count != 1) {
    printf("ERR ARGS\n");
    return;
  }
  Unit units[MAX_UNITS];
  int i = 0;
  while (i < world->unit_count) {
    units[i] = world->units[i];
    i += 1;
  }
  qsort(units, (size_t)world->unit_count, sizeof(Unit), cmp_state_id);
  int active = count_status(world, ACTIVE);
  int defeated = count_status(world, DEFEATED);
  printf("STATE %d %d %d %d %d\n", world->sectors, world->supply_left,
         active, defeated, world->unit_count);
  i = 0;
  while (i < world->unit_count) {
    printf("U %d %s %d %d %s\n", units[i].id, units[i].name, units[i].power,
           units[i].sector, status_name(units[i].status));
    i += 1;
  }
}

static int dispatch(World *world, History *log, char *tokens[], int count) {
  char command[32];
  copy_text(command, sizeof(command), tokens[0]);
  upper_text(command);
  if (strcmp(command, "QUIT") == 0) {
    return 0;
  }
  if (strcmp(command, "INIT") == 0) {
    cmd_init(world, log, tokens, count);
    return 1;
  }
  if (!world->ready) {
    printf("ERR STATE\n");
    return 1;
  }
  if (strcmp(command, "UNDO") == 0) {
    if (count != 1) {
      printf("ERR ARGS\n");
      return 1;
    }
    int left = history_undo(world, log);
    if (left < 0) {
      printf("ERR UNDO_EMPTY\n");
    } else {
      printf("OK UNDO %d\n", left);
    }
    return 1;
  }
  if (strcmp(command, "STATE") == 0) {
    cmd_state(world, tokens, count);
    return 1;
  }
  if (strcmp(command, "QUERY") == 0) {
    cmd_query(world, tokens, count);
    return 1;
  }
  if (strcmp(command, "RANK") == 0) {
    cmd_rank(world, tokens, count);
    return 1;
  }
  if (strcmp(command, "STATS") == 0) {
    cmd_stats(world, tokens, count);
    return 1;
  }
  if (strcmp(command, "DEPLOY") == 0) {
    history_push(log, world);
    if (cmd_deploy(world, tokens, count) != 0) {
      history_undo(world, log);
    }
    return 1;
  }
  if (strcmp(command, "MOVE") == 0) {
    history_push(log, world);
    if (cmd_move(world, tokens, count) != 0) {
      history_undo(world, log);
    }
    return 1;
  }
  if (strcmp(command, "ACT") == 0) {
    history_push(log, world);
    if (cmd_act(world, tokens, count) != 0) {
      history_undo(world, log);
    }
    return 1;
  }
  printf("ERR UNKNOWN\n");
  return 1;
}

int main(void) {
  char line[1024];
  World *world = (World *)malloc(sizeof(World));
  History *log = (History *)malloc(sizeof(History));
  if (world == NULL || log == NULL) {
    return 1;
  }
  world_init(world);
  history_init(log);
  while (fgets(line, sizeof(line), stdin) != NULL) {
    char *tokens[MAX_TOKENS];
    int count = split_line(line, tokens, MAX_TOKENS);
    if (count == 0) {
      continue;
    }
    if (dispatch(world, log, tokens, count) == 0) {
      break;
    }
  }
  free(world);
  free(log);
  return 0;
}

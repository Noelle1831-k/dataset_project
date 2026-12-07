#include "app.h"

static void dispatch(World *world, const TokenList *toks) {
  const char *command = toks->tokens[0];
  if (strcmp(command, "INIT") == 0) {
    cmd_init(world, toks);
    return;
  }
  if (!world->initialized) {
    printf("ERR NOINIT\n");
    return;
  }
  if (strcmp(command, "ADD") == 0) {
    cmd_add(world, toks);
  } else if (strcmp(command, "UPDATE") == 0) {
    cmd_update(world, toks);
  } else if (strcmp(command, "DELETE") == 0) {
    cmd_delete(world, toks);
  } else if (strcmp(command, "UNDO") == 0) {
    cmd_undo(world, toks);
  } else if (strcmp(command, "LIST") == 0) {
    cmd_list(world, toks);
  } else if (strcmp(command, "TOP") == 0) {
    cmd_top(world, toks);
  } else if (strcmp(command, "STATS") == 0) {
    cmd_stats(world, toks);
  } else {
    printf("ERR DOMAIN\n");
  }
}

int main(void) {
  static World world;
  static char line[8192];
  world_init(&world);
  while (fgets(line, sizeof(line), stdin) != NULL) {
    TokenList toks;
    tokenize(line, &toks);
    if (toks.count == 0) {
      continue;
    }
    if (strcmp(toks.tokens[0], "QUIT") == 0) {
      break;
    }
    dispatch(&world, &toks);
  }
  return 0;
}

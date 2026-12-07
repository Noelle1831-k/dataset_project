#include "app.h"

static int doInit(World *w, History *h, char tokens[MAX_TOKENS][TOKEN_LEN], int ntok) {
  if (ntok != 3) {
    printf("ERR ARGS\n");
    return 1;
  }
  long long width = 0;
  long long height = 0;
  if (!parseIntArg(tokens, ntok, 1, 1, 99, &width) ||
      !parseIntArg(tokens, ntok, 2, 1, 99, &height)) {
    printf("ERR RANGE\n");
    return 1;
  }
  worldReset(w, (int)width, (int)height);
  historyClear(h);
  printf("OK INIT %lld %lld\n", width, height);
  return 0;
}

static int mutate(World *w, History *h, int op, char tokens[MAX_TOKENS][TOKEN_LEN], int ntok) {
  historyPush(h, w);
  int rc = 0;
  if (op == 0) {
    rc = addEntity(w, tokens, ntok);
  } else if (op == 1) {
    rc = moveEntity(w, tokens, ntok);
  } else if (op == 2) {
    rc = shoot(w, tokens, ntok);
  } else {
    rc = stepCommand(w, tokens, ntok);
  }
  if (rc != 0) {
    historyCancel(h);
    return rc;
  }
  historyCommit(h);
  return 0;
}

static int doUndo(World *w, History *h, char tokens[MAX_TOKENS][TOKEN_LEN], int ntok) {
  if (ntok != 2) {
    printf("ERR ARGS\n");
    return 1;
  }
  long long n = 0;
  if (!parseIntArg(tokens, ntok, 1, 1, 50, &n)) {
    printf("ERR RANGE\n");
    return 1;
  }
  return undoCommand(w, h, n);
}

int dispatch(World *w, History *h, char tokens[MAX_TOKENS][TOKEN_LEN], int ntok) {
  if (strcmp(tokens[0], "INIT") == 0) {
    return doInit(w, h, tokens, ntok);
  }
  if (!w->inited) {
    printf("ERR NOINIT\n");
    return 1;
  }
  if (strcmp(tokens[0], "ADD") == 0) {
    return mutate(w, h, 0, tokens, ntok);
  }
  if (strcmp(tokens[0], "MOVE") == 0) {
    return mutate(w, h, 1, tokens, ntok);
  }
  if (strcmp(tokens[0], "SHOOT") == 0) {
    return mutate(w, h, 2, tokens, ntok);
  }
  if (strcmp(tokens[0], "STEP") == 0) {
    return mutate(w, h, 3, tokens, ntok);
  }
  if (strcmp(tokens[0], "UNDO") == 0) {
    return doUndo(w, h, tokens, ntok);
  }
  if (strcmp(tokens[0], "QUERY") == 0) {
    dispatchQuery(w, tokens, ntok);
    return 0;
  }
  if (strcmp(tokens[0], "RANK") == 0) {
    rankCommand(w, tokens, ntok);
    return 0;
  }
  if (strcmp(tokens[0], "STATS") == 0) {
    if (ntok != 1) {
      printf("ERR ARGS\n");
      return 1;
    }
    statsReport(w, h);
    return 0;
  }
  if (strcmp(tokens[0], "STATE") == 0) {
    if (ntok != 1) {
      printf("ERR ARGS\n");
      return 1;
    }
    stateReport(w, h);
    return 0;
  }
  printf("ERR SYNTAX\n");
  return 1;
}

int main(void) {
  static World world;
  static History hist;
  world.inited = 0;
  world.width = 10;
  world.height = 10;
  world.tick = 0;
  world.entityCount = 0;
  world.shotCount = 0;
  world.score = 0;
  world.kills = 0;
  world.losses = 0;
  world.nextPid = 1;
  hist.start = 0;
  hist.count = 0;
  char line[4096];
  while (fgets(line, sizeof(line), stdin) != NULL) {
    char tokens[MAX_TOKENS][TOKEN_LEN];
    int ntok = tokenize(line, tokens);
    if (ntok == 0) {
      continue;
    }
    if (strcmp(tokens[0], "QUIT") == 0) {
      break;
    }
    dispatch(&world, &hist, tokens, ntok);
  }
  return 0;
}

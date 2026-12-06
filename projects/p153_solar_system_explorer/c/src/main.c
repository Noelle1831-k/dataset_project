#include "app.h"

static void simulate_body(Store *store, Reply *reply, char tokens[][64], int ntok) {
  if (ntok != 3) {
    reply_add(reply, "ERR SYNTAX");
    return;
  }
  const char *bid = tokens[1];
  if (!valid_id(bid)) {
    reply_add(reply, "ERR BAD_ID");
    return;
  }
  Body *body = store_find(store, bid);
  if (body == NULL) {
    reply_add(reply, "ERR NOT_FOUND");
    return;
  }
  ll days = 0;
  if (!parse_int_strict(tokens[2], &days) || days < 0) {
    reply_add(reply, "ERR BAD_VALUE");
    return;
  }
  ll orbits = days / body->orbit;
  ll remainder = days % body->orbit;
  ll phase = (remainder * 360) / body->orbit;
  char line[128];
  snprintf(line, sizeof(line), "OK SIM %s orbits=%lld rem=%lld phase=%lld",
           bid, orbits, remainder, phase);
  reply_add(reply, line);
}

static void path_of(Store *store, Reply *reply, char tokens[][64], int ntok) {
  if (ntok != 2) {
    reply_add(reply, "ERR SYNTAX");
    return;
  }
  const char *bid = tokens[1];
  if (!valid_id(bid)) {
    reply_add(reply, "ERR BAD_ID");
    return;
  }
  if (!store_has(store, bid)) {
    reply_add(reply, "ERR NOT_FOUND");
    return;
  }
  char path[MAX_BODIES + 1][32];
  int count = store_chain(store, bid, path, MAX_BODIES + 1);
  if (count < 0) {
    reply_add(reply, "ERR CYCLE");
    return;
  }
  char line[40000];
  size_t used = (size_t)snprintf(line, sizeof(line), "OK PATH %s depth=%d chain=%s",
                                 bid, count - 1, path[0]);
  for (int i = 1; i < count; i += 1) {
    size_t left = sizeof(line) - used;
    if (left < 4) {
      break;
    }
    int added = snprintf(line + used, left, ">%s", path[i]);
    if (added < 0) {
      break;
    }
    used += (size_t)added;
  }
  reply_add(reply, line);
}

void dispatch(Store *store, Reply *reply, char tokens[][64], int ntok) {
  if (strcmp(tokens[0], "ADD") == 0) {
    cmd_add(store, reply, tokens, ntok);
  } else if (strcmp(tokens[0], "UPDATE") == 0) {
    cmd_update(store, reply, tokens, ntok);
  } else if (strcmp(tokens[0], "DEL") == 0) {
    cmd_del(store, reply, tokens, ntok);
  } else if (strcmp(tokens[0], "UNDO") == 0) {
    if (ntok != 1) {
      reply_add(reply, "ERR SYNTAX");
    } else {
      cmd_undo(store, reply);
    }
  } else if (strcmp(tokens[0], "LIST") == 0) {
    cmd_list(store, reply, tokens, ntok);
  } else if (strcmp(tokens[0], "TOPK") == 0) {
    cmd_topk(store, reply, tokens, ntok);
  } else if (strcmp(tokens[0], "SIM") == 0) {
    simulate_body(store, reply, tokens, ntok);
  } else if (strcmp(tokens[0], "PATH") == 0) {
    path_of(store, reply, tokens, ntok);
  } else if (strcmp(tokens[0], "WINDOW") == 0) {
    cmd_window(store, reply, tokens, ntok);
  } else if (strcmp(tokens[0], "STATS") == 0) {
    if (ntok != 1) {
      reply_add(reply, "ERR SYNTAX");
    } else {
      cmd_stats(store, reply);
    }
  } else {
    reply_add(reply, "ERR UNKNOWN_CMD");
  }
}

int main(void) {
  Store store;
  memset(&store, 0, sizeof(store));
  char line[4096];
  char tokens[16][64];
  while (fgets(line, sizeof(line), stdin) != NULL) {
    int ntok = tokenize(line, tokens, 16);
    if (ntok == 0) {
      continue;
    }
    if (ntok > 0 && strcmp(tokens[0], "QUIT") == 0) {
      break;
    }
    Reply reply;
    reply_init(&reply);
    dispatch(&store, &reply, tokens, ntok);
    for (int i = 0; i < reply.count; i += 1) {
      printf("%s\n", reply.lines[i]);
    }
    reply_free(&reply);
  }
  return 0;
}

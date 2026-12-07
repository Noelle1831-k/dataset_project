#include "app.h"
#include <ctype.h>

/* Command router and stdin -> stdout execution loop. */

static void handle_init(Store *store, char tokens[][TOKEN_MAX], int argc) {
  if (argc != 3) {
    printf("ERR ARGS\n");
    return;
  }
  long long cash = 0;
  long long cap = 0;
  bool cash_ok = parse_non_negative_token(tokens[1], &cash);
  bool cap_ok = parse_bounds_token(tokens[2], 1, 200, &cap);
  if (!cash_ok || !cap_ok) {
    printf("ERR RANGE\n");
    return;
  }
  store_reset(store, cash, (int)cap);
  printf("OK %lld %lld\n", cash, cap);
}

static void handle_add(Store *store, char tokens[][TOKEN_MAX], int argc) {
  if (argc != 6) {
    printf("ERR ARGS\n");
    return;
  }
  long long cid = 0;
  long long risk = 0;
  long long capital = 0;
  long long goal = 0;
  bool ok = parse_int_token(tokens[1], &cid);
  ok = parse_bounds_token(tokens[3], 1, 5, &risk) && ok;
  ok = parse_non_negative_token(tokens[4], &capital) && ok;
  ok = parse_non_negative_token(tokens[5], &goal) && ok;
  if (!ok || cid <= 0) {
    printf("ERR RANGE\n");
    return;
  }
  if (!name_is_valid(tokens[2])) {
    printf("ERR ARGS\n");
    return;
  }
  const char *err = add_client(store, (int)cid, tokens[2], (int)risk, capital, goal);
  if (err[0] != '\0') {
    printf("ERR %s\n", err);
    return;
  }
  printf("OK %lld\n", cid);
}

static void handle_advise(Store *store, char tokens[][TOKEN_MAX], int argc) {
  if (argc != 6) {
    printf("ERR ARGS\n");
    return;
  }
  long long cid = 0;
  if (!parse_int_token(tokens[1], &cid) || cid <= 0) {
    printf("ERR RANGE\n");
    return;
  }
  int alloc[4] = {0, 0, 0, 0};
  int i = 2;
  while (i < 6) {
    long long part = 0;
    if (!parse_non_negative_token(tokens[i], &part) || part > 10000) {
      printf("ERR RANGE\n");
      return;
    }
    alloc[i - 2] = (int)part;
    i++;
  }
  if (alloc[0] + alloc[1] + alloc[2] + alloc[3] != 10000) {
    printf("ERR SUM\n");
    return;
  }
  const char *err = advise_client(store, (int)cid, alloc);
  if (err[0] != '\0') {
    printf("ERR %s\n", err);
    return;
  }
  Client *client = store_client(store, (int)cid);
  printf("OK %lld %d\n", cid, client->score);
}

static void handle_step(Store *store, char tokens[][TOKEN_MAX], int argc) {
  if (argc != 2) {
    printf("ERR ARGS\n");
    return;
  }
  long long n = 0;
  if (!parse_bounds_token(tokens[1], 1, 1000, &n)) {
    printf("ERR RANGE\n");
    return;
  }
  if (store->capacity == 0) {
    printf("ERR STATE\n");
    return;
  }
  advance_ticks(store, (int)n);
  printf("OK %lld %lld\n", store->tick, store->wealth);
}

static void handle_del(Store *store, char tokens[][TOKEN_MAX], int argc) {
  if (argc != 2) {
    printf("ERR ARGS\n");
    return;
  }
  long long cid = 0;
  if (!parse_int_token(tokens[1], &cid) || cid <= 0) {
    printf("ERR RANGE\n");
    return;
  }
  const char *err = delete_client(store, (int)cid);
  if (err[0] != '\0') {
    printf("ERR %s\n", err);
    return;
  }
  printf("OK %lld\n", cid);
}

static void handle_query(Store *store, char tokens[][TOKEN_MAX], int argc) {
  if (argc != 2) {
    printf("ERR ARGS\n");
    return;
  }
  long long cid = 0;
  if (!parse_int_token(tokens[1], &cid) || cid <= 0) {
    printf("ERR RANGE\n");
    return;
  }
  Client *client = store_client(store, (int)cid);
  if (client == NULL) {
    printf("ERR NOTFOUND\n");
    return;
  }
  char line[192];
  char alloc[96];
  client_line(client, line, sizeof(line));
  alloc_line(client, alloc, sizeof(alloc));
  printf("%s\n%s\n", line, alloc);
}

static void handle_list(Store *store, char tokens[][TOKEN_MAX], int argc) {
  int risk = -1;
  if (argc > 1) {
    if (argc != 2) {
      printf("ERR ARGS\n");
      return;
    }
    long long value = 0;
    if (!parse_bounds_token(tokens[1], 1, 5, &value)) {
      printf("ERR RANGE\n");
      return;
    }
    risk = (int)value;
  }
  int picked[MAX_CLIENTS];
  int count = select_clients(store, risk, picked, MAX_CLIENTS);
  if (count == 0) {
    printf("EMPTY\n");
    return;
  }
  char line[192];
  for (int i = 0; i < count; i++) {
    client_line(&store->clients[picked[i]], line, sizeof(line));
    printf("%s\n", line);
  }
}

static void handle_rank(Store *store, char tokens[][TOKEN_MAX], int argc) {
  if (argc != 2) {
    printf("ERR ARGS\n");
    return;
  }
  long long k = 0;
  if (!parse_bounds_token(tokens[1], 1, 200, &k)) {
    printf("ERR RANGE\n");
    return;
  }
  int picked[MAX_CLIENTS];
  int count = top_k(store, (int)k, picked, MAX_CLIENTS);
  if (count == 0) {
    printf("EMPTY\n");
    return;
  }
  char line[192];
  for (int i = 0; i < count; i++) {
    client_line(&store->clients[picked[i]], line, sizeof(line));
    printf("%d %s\n", i + 1, line);
  }
}

static void handle_stats(Store *store, int argc) {
  if (argc != 1) {
    printf("ERR ARGS\n");
    return;
  }
  char line[256];
  stats_line(store, line, sizeof(line));
  printf("%s\n", line);
  printf("DETAIL %d %d\n", median_score(store), outlier_count(store));
}

static void dispatch(Store *store, char *line) {
  char tokens[MAX_TOKENS][TOKEN_MAX];
  int argc = tokenize_line(line, tokens, MAX_TOKENS);
  if (argc == 0) {
    return;
  }
  for (int i = 0; tokens[0][i] != '\0'; i++) {
    tokens[0][i] = (char)toupper((unsigned char)tokens[0][i]);
  }
  const char *cmd = tokens[0];
  if (strcmp(cmd, "INIT") == 0) {
    handle_init(store, tokens, argc);
  } else if (strcmp(cmd, "ADDCLIENT") == 0) {
    handle_add(store, tokens, argc);
  } else if (strcmp(cmd, "ADVISE") == 0) {
    handle_advise(store, tokens, argc);
  } else if (strcmp(cmd, "STEP") == 0) {
    handle_step(store, tokens, argc);
  } else if (strcmp(cmd, "DELCLIENT") == 0) {
    handle_del(store, tokens, argc);
  } else if (strcmp(cmd, "QUERY") == 0) {
    handle_query(store, tokens, argc);
  } else if (strcmp(cmd, "LIST") == 0) {
    handle_list(store, tokens, argc);
  } else if (strcmp(cmd, "RANK") == 0) {
    handle_rank(store, tokens, argc);
  } else if (strcmp(cmd, "STATS") == 0) {
    handle_stats(store, argc);
  } else if (strcmp(cmd, "STATE") == 0) {
    if (argc != 1) {
      printf("ERR ARGS\n");
      return;
    }
    char line[160];
    state_line(store, line, sizeof(line));
    printf("%s\n", line);
  } else if (strcmp(cmd, "UNDO") == 0) {
    if (argc != 1) {
      printf("ERR ARGS\n");
      return;
    }
    const char *kind = record_undo(store);
    if (kind[0] == '\0') {
      printf("ERR EMPTY\n");
      return;
    }
    printf("OK UNDO %s\n", kind);
  } else {
    printf("ERR SYNTAX\n");
  }
}

static bool is_quit(const char *line) {
  char up[LINE_MAX_LEN];
  size_t i = 0;
  while (line[i] != '\0' && i < LINE_MAX_LEN - 1) {
    up[i] = (char)toupper((unsigned char)line[i]);
    i++;
  }
  up[i] = '\0';
  return strcmp(up, "QUIT") == 0;
}

int main(void) {
  Store store;
  store_reset(&store, 0, 0);
  char raw[LINE_MAX_LEN];
  while (fgets(raw, sizeof(raw), stdin) != NULL) {
    trim_line(raw);
    if (raw[0] == '\0') {
      continue;
    }
    if (is_quit(raw)) {
      break;
    }
    dispatch(&store, raw);
  }
  return 0;
}

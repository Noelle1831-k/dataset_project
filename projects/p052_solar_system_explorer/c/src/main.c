#include "app.h"

static int dispatch(Store *st, History *log, const char *name,
    char (*args)[TOKEN_MAX], int argc, char *out, size_t cap) {
  if (strcmp(name, "INIT") == 0) {
    return op_init(st, log, args, argc, out, cap);
  }
  if (strcmp(name, "VISIT") == 0) {
    return op_visit(st, log, args, argc, out, cap);
  }
  if (strcmp(name, "SCAN") == 0) {
    return op_scan(st, log, args, argc, out, cap);
  }
  if (strcmp(name, "REPAIR") == 0) {
    return op_repair(st, log, args, argc, out, cap);
  }
  if (strcmp(name, "UNDO") == 0) {
    return op_undo(st, log, args, argc, out, cap);
  }
  if (strcmp(name, "REPORT") == 0) {
    return op_report(st, args, argc, out, cap);
  }
  if (strcmp(name, "CATALOG") == 0) {
    return op_catalog(st, args, argc, out, cap);
  }
  if (strcmp(name, "RANK") == 0) {
    return op_rank(st, args, argc, out, cap);
  }
  if (strcmp(name, "STATS") == 0) {
    return op_stats(st, args, argc, out, cap);
  }
  return snprintf(out, cap, "ERR SYNTAX");
}

static void run(void) {
  Store store;
  History log;
  new_store(&store);
  log.len = 0;
  char line[8192];
  char tokens[MAX_TOKENS][TOKEN_MAX];
  char out[8192];
  while (fgets(line, sizeof(line), stdin) != NULL) {
    int argc = tokenize(line, tokens, MAX_TOKENS);
    if (argc == 0) {
      continue;
    }
    if (strcmp(tokens[0], "QUIT") == 0) {
      return;
    }
    dispatch(&store, &log, tokens[0], &tokens[1], argc - 1, out, sizeof(out));
    if (out[0] != '\0') {
      printf("%s\n", out);
    }
  }
}

int main(void) {
  run();
  return 0;
}

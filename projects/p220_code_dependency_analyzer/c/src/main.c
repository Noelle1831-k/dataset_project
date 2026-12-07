#include "app.h"

static Store store;
static History history;
static char output[MAX_LINE];

static void emit(const char *text) {
  printf("%s\n", text);
}

static bool read_id(const char *text, int *out, const char **error) {
  long long value = 0;
  if (!parse_integer(text, &value)) {
    *error = "ERR PARSE";
    return false;
  }
  if (value < 1 || value > MAX_ID) {
    *error = "ERR ARGS";
    return false;
  }
  *out = (int)value;
  return true;
}

static const char *reject_status(int status, int nid) {
  static char buffer[MAX_TOKEN];
  if (status == M_DUP) {
    snprintf(buffer, sizeof(buffer), "ERR DUP %d", nid);
    return buffer;
  }
  if (status == M_NOTFOUND) {
    snprintf(buffer, sizeof(buffer), "ERR NOTFOUND %d", nid);
    return buffer;
  }
  if (status == M_FULL) {
    return "ERR FULL";
  }
  return "ERR ARGS";
}

static void handle_add(char tokens[MAX_TOKENS][MAX_TOKEN], int count) {
  if (count != 5) {
    emit("ERR PARSE");
    return;
  }
  int nid = 0;
  const char *error = NULL;
  if (!read_id(tokens[1], &nid, &error)) {
    emit(error);
    return;
  }
  if (!is_name(tokens[2])) {
    emit("ERR ARGS");
    return;
  }
  char kind[16];
  if (!parse_kind(tokens[3], kind)) {
    snprintf(output, sizeof(output), "ERR KIND %s", tokens[3]);
    emit(output);
    return;
  }
  long long raw_loc = 0;
  if (!parse_integer(tokens[4], &raw_loc)) {
    emit("ERR PARSE");
    return;
  }
  if (raw_loc < 0 || raw_loc > MAX_LOC) {
    emit("ERR ARGS");
    return;
  }
  int status = insert_node(&store, &history, nid, tokens[2], kind, (int)raw_loc);
  if (status == M_OK) {
    snprintf(output, sizeof(output), "OK ADDED %d", nid);
    emit(output);
  } else {
    emit(reject_status(status, nid));
  }
}

static void handle_dep(char tokens[MAX_TOKENS][MAX_TOKEN], int count, bool linked) {
  if (count != 3) {
    emit("ERR PARSE");
    return;
  }
  int src = 0;
  int dst = 0;
  const char *error = NULL;
  if (!read_id(tokens[1], &src, &error)) {
    emit(error);
    return;
  }
  if (!read_id(tokens[2], &dst, &error)) {
    emit(error);
    return;
  }
  if (src == dst) {
    snprintf(output, sizeof(output), "ERR SELF %d", src);
    emit(output);
    return;
  }
  if (!store_has_node(&store, src)) {
    snprintf(output, sizeof(output), "ERR NOTFOUND %d", src);
    emit(output);
    return;
  }
  if (!store_has_node(&store, dst)) {
    snprintf(output, sizeof(output), "ERR NOTFOUND %d", dst);
    emit(output);
    return;
  }
  int status;
  if (linked) {
    status = link_nodes(&store, &history, src, dst);
  } else {
    status = unlink_nodes(&store, &history, src, dst);
  }
  if (status == M_OK) {
    snprintf(output, sizeof(output), linked ? "OK DEP %d %d" : "OK UNDEP %d %d", src, dst);
    emit(output);
  } else if (status == M_NOEDGE) {
    snprintf(output, sizeof(output), "ERR NOEDGE %d %d", src, dst);
    emit(output);
  } else {
    emit(reject_status(status, src));
  }
}

static void handle_del(char tokens[MAX_TOKENS][MAX_TOKEN], int count) {
  if (count != 2) {
    emit("ERR PARSE");
    return;
  }
  int nid = 0;
  const char *error = NULL;
  if (!read_id(tokens[1], &nid, &error)) {
    emit(error);
    return;
  }
  int removed = 0;
  int status = delete_node(&store, &history, nid, &removed);
  if (status == M_OK) {
    snprintf(output, sizeof(output), "OK DEL %d %d", nid, removed);
    emit(output);
  } else {
    snprintf(output, sizeof(output), "ERR NOTFOUND %d", nid);
    emit(output);
  }
}

static void handle_impact(char tokens[MAX_TOKENS][MAX_TOKEN], int count) {
  if (count != 2) {
    emit("ERR PARSE");
    return;
  }
  int nid = 0;
  const char *error = NULL;
  if (!read_id(tokens[1], &nid, &error)) {
    emit(error);
    return;
  }
  if (!store_has_node(&store, nid)) {
    snprintf(output, sizeof(output), "ERR NOTFOUND %d", nid);
    emit(output);
    return;
  }
  int dependents[MAX_NODES];
  int total = reverse_reach(&store, nid, dependents);
  impact_line(nid, dependents, total, output, sizeof(output));
  emit(output);
}

static void handle_cycle(char tokens[MAX_TOKENS][MAX_TOKEN], int count) {
  (void)tokens;
  if (count != 1) {
    emit("ERR PARSE");
    return;
  }
  int cycle[MAX_NODES];
  int length = find_cycle(&store, cycle);
  cycle_line(length, cycle, output, sizeof(output));
  emit(output);
}

static void handle_rank(char tokens[MAX_TOKENS][MAX_TOKEN], int count) {
  if (count != 2 && count != 3) {
    emit("ERR PARSE");
    return;
  }
  long long k = 0;
  if (!parse_integer(tokens[1], &k)) {
    emit("ERR PARSE");
    return;
  }
  if (k < 1 || k > MAX_ID) {
    emit("ERR ARGS");
    return;
  }
  char kind[16];
  const char *kind_ptr = NULL;
  if (count == 3) {
    if (!parse_kind(tokens[2], kind)) {
      snprintf(output, sizeof(output), "ERR KIND %s", tokens[2]);
      emit(output);
      return;
    }
    kind_ptr = kind;
  }
  ScorePair pairs[MAX_NODES];
  int selected = rank_nodes(&store, (int)k, kind_ptr, pairs);
  rank_line((int)k, pairs, selected, output, sizeof(output));
  emit(output);
}

static void handle_stats(char tokens[MAX_TOKENS][MAX_TOKEN], int count) {
  (void)tokens;
  if (count != 1) {
    emit("ERR PARSE");
    return;
  }
  stats_line(&store, output, sizeof(output));
  emit(output);
}

static void handle_undo(char tokens[MAX_TOKENS][MAX_TOKEN], int count) {
  if (count != 2) {
    emit("ERR PARSE");
    return;
  }
  long long amount = 0;
  if (!parse_integer(tokens[1], &amount)) {
    emit("ERR PARSE");
    return;
  }
  if (amount < 1 || amount > MAX_HISTORY) {
    emit("ERR ARGS");
    return;
  }
  int applied = history_undo(&store, &history, (int)amount);
  snprintf(output, sizeof(output), "OK UNDO %d", applied);
  emit(output);
}

static void dispatch(char tokens[MAX_TOKENS][MAX_TOKEN], int count) {
  const char *command = tokens[0];
  if (strcmp(command, "ADD") == 0) {
    handle_add(tokens, count);
  } else if (strcmp(command, "DEP") == 0) {
    handle_dep(tokens, count, true);
  } else if (strcmp(command, "UNDEP") == 0) {
    handle_dep(tokens, count, false);
  } else if (strcmp(command, "DEL") == 0) {
    handle_del(tokens, count);
  } else if (strcmp(command, "IMPACT") == 0) {
    handle_impact(tokens, count);
  } else if (strcmp(command, "CYCLE") == 0) {
    handle_cycle(tokens, count);
  } else if (strcmp(command, "RANK") == 0) {
    handle_rank(tokens, count);
  } else if (strcmp(command, "STATS") == 0) {
    handle_stats(tokens, count);
  } else if (strcmp(command, "UNDO") == 0) {
    handle_undo(tokens, count);
  } else {
    snprintf(output, sizeof(output), "ERR UNKNOWN %s", command);
    emit(output);
  }
}

int main(void) {
  char line[MAX_LINE];
  char tokens[MAX_TOKENS][MAX_TOKEN];
  store_init(&store);
  history_init(&history);
  while (fgets(line, sizeof(line), stdin) != NULL) {
    int count = tokenize(line, tokens);
    if (count == 0) {
      continue;
    }
    if (strcmp(tokens[0], "QUIT") == 0) {
      if (count != 1) {
        emit("ERR PARSE");
        continue;
      }
      emit("OK BYE");
      return 0;
    }
    dispatch(tokens, count);
  }
  return 0;
}

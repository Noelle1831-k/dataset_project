#include "app.h"

static void dispatch(Store *state, History *hist, char fields[][FIELD_MAX], int nfields) {
  const char *cmd = fields[0];
  if (strcmp(cmd, "INIT") == 0) {
    if (nfields != 1) {
      printf("ERR ARG\n");
      return;
    }
    store_init(state);
    history_clear(hist);
    printf("OK INIT\n");
    return;
  }
  if (strcmp(cmd, "ADD") == 0) {
    cmd_add(state, hist, fields, nfields);
    return;
  }
  if (strcmp(cmd, "RECORD") == 0) {
    cmd_record(state, hist, fields, nfields);
    return;
  }
  if (strcmp(cmd, "DEL") == 0) {
    cmd_del(state, hist, fields, nfields);
    return;
  }
  if (strcmp(cmd, "UNDO") == 0) {
    if (nfields != 1) {
      printf("ERR ARG\n");
      return;
    }
    char action[16];
    if (!undo_snapshot(hist, state, action, (int)sizeof(action))) {
      printf("ERR NO_UNDO\n");
      return;
    }
    printf("OK UNDO %s\n", action);
    return;
  }
  if (strcmp(cmd, "SHOW") == 0) {
    cmd_show(state, fields, nfields);
    return;
  }
  if (strcmp(cmd, "LIST") == 0) {
    cmd_list(state, fields, nfields);
    return;
  }
  if (strcmp(cmd, "RANK") == 0) {
    cmd_rank(state, fields, nfields);
    return;
  }
  if (strcmp(cmd, "STATS") == 0) {
    cmd_stats(state, fields, nfields);
    return;
  }
  printf("ERR CMD\n");
}

int main(void) {
  Store state;
  History hist;
  store_init(&state);
  history_init(&hist);
  char line[1024];
  char fields[8][FIELD_MAX];
  while (fgets(line, (int)sizeof(line), stdin) != NULL) {
    int nfields = split_fields(line, fields, 8);
    if (nfields <= 0) {
      continue;
    }
    if (strcmp(fields[0], "QUIT") == 0) {
      printf("OK QUIT\n");
      break;
    }
    dispatch(&state, &hist, fields, nfields);
  }
  return 0;
}

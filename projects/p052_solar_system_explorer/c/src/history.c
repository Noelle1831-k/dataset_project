#include "app.h"

void push(History *log, const Store *current) {
  if (log->len < HISTORY_CAP) {
    log->snaps[log->len] = *current;
    log->len += 1;
    return;
  }
  for (int i = 1; i < HISTORY_CAP; i += 1) {
    log->snaps[i - 1] = log->snaps[i];
  }
  log->snaps[HISTORY_CAP - 1] = *current;
}

int depth(const History *log) {
  return log->len;
}

void restore(Store *current, const Store *snapshot) {
  *current = *snapshot;
}

int op_undo(Store *current, History *log, char (*args)[TOKEN_MAX], int argc,
    char *out, size_t cap) {
  if (argc != 1) {
    return snprintf(out, cap, "ERR SYNTAX");
  }
  int count = 0;
  if (!parse_range(args[0], 1, HISTORY_CAP, &count)) {
    return snprintf(out, cap, "ERR ARG");
  }
  if (log->len == 0) {
    return snprintf(out, cap, "ERR NO_HISTORY");
  }
  int applied = 0;
  while (applied < count && log->len > 0) {
    log->len -= 1;
    restore(current, &log->snaps[log->len]);
    applied += 1;
  }
  return snprintf(out, cap, "UNDO %d depth=%d", applied, log->len);
}

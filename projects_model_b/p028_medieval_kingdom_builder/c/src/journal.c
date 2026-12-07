#include "common.h"

void jrn_init(Journal *log) {
  log->count = 0;
}

void jrn_record(Journal *log, const Kingdom *realm) {
  int index = 0;
  if (log->count >= JOURNAL_LIMIT) {
    for (index = 1; index < log->count; ++index) {
      log->snaps[index - 1] = log->snaps[index];
    }
    log->count -= 1;
  }
  log->snaps[log->count] = *realm;
  log->count += 1;
}

int jrn_size(const Journal *log) {
  return log->count;
}

bool jrn_restore(Journal *log, int64_t steps, Kingdom *out) {
  int back = 0;
  if (steps < 1 || steps > (int64_t)log->count) {
    return false;
  }
  back = (int)steps;
  *out = log->snaps[log->count - back];
  log->count -= back;
  return true;
}

void jrn_clear(Journal *log) {
  log->count = 0;
}

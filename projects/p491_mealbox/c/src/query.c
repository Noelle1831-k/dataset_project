#include "app.h"

/* Read-only predicates: status filtering, listing and occurrence scans. */

int resolve_status(const char *tok) {
  if (strcmp(tok, "OPEN") == 0) {
    return STATUS_OPEN;
  }
  if (strcmp(tok, "CONFIRMED") == 0) {
    return STATUS_CONFIRMED;
  }
  if (strcmp(tok, "CANCELLED") == 0) {
    return STATUS_CANCELLED;
  }
  if (strcmp(tok, "ALL") == 0) {
    return -1;
  }
  return -2;
}

void status_counts(State *state, int counts[3]) {
  counts[0] = 0;
  counts[1] = 0;
  counts[2] = 0;
  int i = 0;
  while (i < state->box_count) {
    int code = state->boxes[i].status;
    if (code >= 0 && code < 3) {
      counts[code] += 1;
    } else {
      counts[0] += 1;
    }
    i += 1;
  }
}

int select_boxes(State *state, int status, Box **out, int max_out) {
  int count = 0;
  int i = 0;
  while (i < state->box_count) {
    Box *box = &state->boxes[i];
    if (status == -1 || box->status == status) {
      if (count < max_out) {
        out[count] = box;
        count += 1;
      }
    }
    i += 1;
  }
  i = 1;
  while (i < count) {
    Box *key = out[i];
    int j = i - 1;
    while (j >= 0 && out[j]->id > key->id) {
      out[j + 1] = out[j];
      j -= 1;
    }
    out[j + 1] = key;
    i += 1;
  }
  return count;
}

void format_box_row(const Box *box, char *buffer, size_t cap) {
  snprintf(buffer, cap, "%d %s %d %s %d %lld", box->id, box->user, box->day,
           status_name(box->status), box->pick_count, box->total);
}

long long box_pick_total(State *state, int status) {
  long long total = 0;
  int i = 0;
  while (i < state->box_count) {
    Box *box = &state->boxes[i];
    if (status == -1 || box->status == status) {
      total += box->pick_count;
    }
    i += 1;
  }
  return total;
}

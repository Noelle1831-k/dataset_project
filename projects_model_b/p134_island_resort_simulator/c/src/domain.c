#include "common.h"

Facility dom_make(const char *id, const char *kind, int64_t cost, int64_t appeal, int64_t capacity) {
  Facility facility;
  memset(&facility, 0, sizeof(facility));
  strcpy(facility.id, id);
  strcpy(facility.kind, kind);
  facility.cost = cost;
  facility.appeal = appeal;
  facility.capacity = capacity;
  return facility;
}

const char *dom_status(const State *state) {
  return (state->target > 0 && state->reputation >= state->target) ? "TARGET" : "OPEN";
}

void dom_capture(const State *state, const Registry *registry, Snapshot *out) {
  out->state = *state;
  out->n = registry->n;
  out->items = NULL;
  if (out->n > 0) {
    out->items = (Facility *)malloc((size_t)out->n * sizeof(Facility));
    if (out->items != NULL) memcpy(out->items, registry->items, (size_t)out->n * sizeof(Facility));
  }
}

void dom_free(Snapshot *snapshot) {
  free(snapshot->items);
  snapshot->items = NULL;
  snapshot->n = 0;
}

void dom_restore(State *state, Registry *registry, const Snapshot *snapshot) {
  *state = snapshot->state;
  registry->n = snapshot->n;
  if (snapshot->n > 0) memcpy(registry->items, snapshot->items, (size_t)snapshot->n * sizeof(Facility));
}

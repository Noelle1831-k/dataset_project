#include "app.h"

Outcome outcome_error(const char *code) {
  Outcome out;
  memset(&out, 0, sizeof(out));
  out.ok = 0;
  copy_text(out.text, sizeof(out.text), code);
  out.record.kind = -1;
  out.record.has_snapshot = 0;
  return out;
}

Outcome mutation_add(Store *store, const char *id, const char *name, int root, const int *degrees, int deg_count) {
  if (store_get(store, id) != NULL) {
    return outcome_error("ERR DUP");
  }
  if (store->count >= SCALE_CAPACITY) {
    return outcome_error("ERR LIMIT");
  }
  Scale scale;
  scale_init(&scale, id, name, root, degrees, deg_count);
  store_insert(store, &scale);
  Outcome out;
  memset(&out, 0, sizeof(out));
  out.ok = 1;
  snprintf(out.text, sizeof(out.text), "OK ADD %s", id);
  out.record.kind = 0;
  copy_text(out.record.id, sizeof(out.record.id), id);
  out.record.has_snapshot = 0;
  return out;
}

Outcome mutation_del(Store *store, const char *id) {
  Scale gone;
  if (!store_remove(store, id, &gone)) {
    return outcome_error("ERR NOTFOUND");
  }
  Outcome out;
  memset(&out, 0, sizeof(out));
  out.ok = 1;
  snprintf(out.text, sizeof(out.text), "OK DEL %s", id);
  out.record.kind = 1;
  copy_text(out.record.id, sizeof(out.record.id), id);
  out.record.snapshot = gone;
  out.record.has_snapshot = 1;
  return out;
}

Outcome mutation_transpose(Store *store, const char *id, int delta) {
  Scale *scale = store_get(store, id);
  if (scale == NULL) {
    return outcome_error("ERR NOTFOUND");
  }
  int raw = scale->root + delta;
  scale->root = ((raw % 12) + 12) % 12;
  scale->rev += 1;
  Outcome out;
  memset(&out, 0, sizeof(out));
  out.ok = 1;
  snprintf(out.text, sizeof(out.text), "OK TRANSPOSE %s %d", id, scale->root);
  out.record.kind = 2;
  copy_text(out.record.id, sizeof(out.record.id), id);
  out.record.delta = delta;
  out.record.has_snapshot = 0;
  return out;
}

Outcome mutation_play(Store *store, const char *id, int n) {
  Scale *scale = store_get(store, id);
  if (scale == NULL) {
    return outcome_error("ERR NOTFOUND");
  }
  Outcome out;
  memset(&out, 0, sizeof(out));
  copy_text(out.text, sizeof(out.text), "PLAY ");
  size_t used = strlen(out.text);
  used += (size_t)snprintf(out.text + used, sizeof(out.text) - used, "%s", id);
  int idx = 0;
  while (idx < n) {
    used += (size_t)snprintf(out.text + used, sizeof(out.text) - used, " %d", scale_note_at(scale, idx));
    idx += 1;
  }
  scale->plays += 1;
  scale->rev += 1;
  out.ok = 1;
  out.record.kind = 3;
  copy_text(out.record.id, sizeof(out.record.id), id);
  out.record.has_snapshot = 0;
  return out;
}

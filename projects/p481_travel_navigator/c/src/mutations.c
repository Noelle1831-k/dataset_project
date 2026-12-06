#include "app.h"

void add_place_cmd(Store *store, int pid, const char *name, const char *category, char *out) {
  if (store_find_place(store, pid) >= 0) {
    strcpy(out, "ERR DUP_ID");
    return;
  }
  if (store_extra_place(store)) {
    strcpy(out, "ERR CAPACITY");
    return;
  }
  store_add_place(store, pid, name, category);
  UndoEntry entry;
  memset(&entry, 0, sizeof(UndoEntry));
  entry.kind = UNDO_ADD_PLACE;
  entry.pid = pid;
  history_record(store, entry);
  snprintf(out, OUT_MAX, "OK ADDPLACE %d", pid);
}

void add_route_cmd(Store *store, int src, int dst, int minutes, const char *mode, char *out) {
  if (store_find_place(store, src) < 0 || store_find_place(store, dst) < 0) {
    strcpy(out, "ERR NO_PLACE");
    return;
  }
  if (store_extra_route(store)) {
    strcpy(out, "ERR CAPACITY");
    return;
  }
  int rid = store_add_route(store, src, dst, minutes, mode);
  if (rid == 0) {
    strcpy(out, "ERR CAPACITY");
    return;
  }
  UndoEntry entry;
  memset(&entry, 0, sizeof(UndoEntry));
  entry.kind = UNDO_ADD_ROUTE;
  entry.value = rid;
  history_record(store, entry);
  snprintf(out, OUT_MAX, "OK ADDROUTE %d %d %d", src, dst, minutes);
}

void del_place_cmd(Store *store, int pid, char *out) {
  int slot = store_find_place(store, pid);
  if (slot < 0) {
    strcpy(out, "ERR NO_PLACE");
    return;
  }
  Place snapshot = store->places[slot];
  int capacity = store->nroutes > 0 ? store->nroutes : 1;
  Route *removed = (Route *)malloc(sizeof(Route) * (size_t)capacity);
  int count = 0;
  int i = 0;
  for (i = 0; i < MAX_ROUTES; i += 1) {
    Route *route = &store->routes[i];
    if (!route->used) {
      continue;
    }
    if (route->src != pid && route->dst != pid) {
      continue;
    }
    if (removed != NULL) {
      removed[count] = *route;
    }
    route->used = 0;
    store->nroutes -= 1;
    count += 1;
  }
  store->places[slot].used = 0;
  store->nplaces -= 1;
  UndoEntry entry;
  memset(&entry, 0, sizeof(UndoEntry));
  entry.kind = UNDO_DEL_PLACE;
  entry.pid = pid;
  entry.value = count;
  entry.place = snapshot;
  entry.routes = removed;
  entry.route_count = (removed != NULL) ? count : 0;
  history_record(store, entry);
  snprintf(out, OUT_MAX, "OK DELPLACE %d %d", pid, count);
}

void mark_cmd(Store *store, int pid, int flag, char *out) {
  int slot = store_find_place(store, pid);
  if (slot < 0) {
    strcpy(out, "ERR NO_PLACE");
    return;
  }
  int old = store->places[slot].landmark;
  store->places[slot].landmark = flag;
  UndoEntry entry;
  memset(&entry, 0, sizeof(UndoEntry));
  entry.kind = UNDO_MARK;
  entry.pid = pid;
  entry.value = old;
  history_record(store, entry);
  snprintf(out, OUT_MAX, "OK MARK %d %d", pid, flag);
}

void contact_cmd(Store *store, int pid, int phone, char *out) {
  int slot = store_find_place(store, pid);
  if (slot < 0) {
    strcpy(out, "ERR NO_PLACE");
    return;
  }
  int old = store->places[slot].contact;
  store->places[slot].contact = phone;
  UndoEntry entry;
  memset(&entry, 0, sizeof(UndoEntry));
  entry.kind = UNDO_CONTACT;
  entry.pid = pid;
  entry.value = old;
  history_record(store, entry);
  snprintf(out, OUT_MAX, "OK CONTACT %d %d", pid, phone);
}

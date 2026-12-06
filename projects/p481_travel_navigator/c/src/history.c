#include "app.h"

static void free_entry_routes(UndoEntry *entry) {
  if (entry->routes != NULL) {
    free(entry->routes);
    entry->routes = NULL;
  }
  entry->route_count = 0;
}

static void restore_place(Store *store, const Place *place) {
  int slot = -1;
  int i = 0;
  for (i = 0; i < MAX_PLACES; i += 1) {
    if (!store->places[i].used) {
      slot = i;
      break;
    }
  }
  if (slot < 0) {
    return;
  }
  store->places[slot] = *place;
  store->places[slot].used = 1;
  store->nplaces += 1;
}

static void restore_route(Store *store, const Route *route) {
  int slot = -1;
  int i = 0;
  for (i = 0; i < MAX_ROUTES; i += 1) {
    if (!store->routes[i].used) {
      slot = i;
      break;
    }
  }
  if (slot < 0) {
    return;
  }
  store->routes[slot] = *route;
  store->routes[slot].used = 1;
  store->nroutes += 1;
}

void history_record(Store *store, UndoEntry entry) {
  if (store->nhistory >= HISTORY_CAP) {
    free_entry_routes(&store->history[0]);
    int i = 1;
    for (i = 1; i < store->nhistory; i += 1) {
      store->history[i - 1] = store->history[i];
    }
    store->nhistory -= 1;
  }
  store->history[store->nhistory] = entry;
  store->nhistory += 1;
}

void history_undo(Store *store, char *out) {
  if (store->nhistory == 0) {
    strcpy(out, "ERR EMPTY_HISTORY");
    return;
  }
  store->nhistory -= 1;
  UndoEntry entry = store->history[store->nhistory];
  memset(&store->history[store->nhistory], 0, sizeof(UndoEntry));
  const char *name = "unknown";
  if (entry.kind == UNDO_ADD_PLACE) {
    name = "addplace";
    store_remove_place(store, entry.pid);
  } else if (entry.kind == UNDO_ADD_ROUTE) {
    name = "addroute";
    int slot = store_find_route(store, entry.value);
    if (slot >= 0) {
      store->routes[slot].used = 0;
      store->nroutes -= 1;
    }
  } else if (entry.kind == UNDO_DEL_PLACE) {
    name = "delplace";
    restore_place(store, &entry.place);
    int i = 0;
    for (i = 0; i < entry.route_count; i += 1) {
      restore_route(store, &entry.routes[i]);
    }
  } else if (entry.kind == UNDO_MARK) {
    name = "mark";
    int slot = store_find_place(store, entry.pid);
    if (slot >= 0) {
      store->places[slot].landmark = entry.value;
    }
  } else if (entry.kind == UNDO_CONTACT) {
    name = "contact";
    int slot = store_find_place(store, entry.pid);
    if (slot >= 0) {
      store->places[slot].contact = entry.value;
    }
  }
  free_entry_routes(&entry);
  snprintf(out, OUT_MAX, "OK UNDO %s", name);
}

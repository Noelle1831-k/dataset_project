#include "app.h"

void store_init(Store *store) {
  memset(store, 0, sizeof(Store));
  store->next_rid = 1;
}

int store_find_place(Store *store, int pid) {
  int i = 0;
  for (i = 0; i < MAX_PLACES; i += 1) {
    if (store->places[i].used && store->places[i].pid == pid) {
      return i;
    }
  }
  return -1;
}

int store_find_route(Store *store, int rid) {
  int i = 0;
  for (i = 0; i < MAX_ROUTES; i += 1) {
    if (store->routes[i].used && store->routes[i].rid == rid) {
      return i;
    }
  }
  return -1;
}

int store_add_place(Store *store, int pid, const char *name, const char *category) {
  int slot = -1;
  int i = 0;
  for (i = 0; i < MAX_PLACES; i += 1) {
    if (!store->places[i].used) {
      slot = i;
      break;
    }
  }
  if (slot < 0) {
    return 0;
  }
  Place *place = &store->places[slot];
  place->pid = pid;
  strcpy(place->name, name);
  strcpy(place->category, category);
  place->landmark = 0;
  place->contact = 0;
  place->used = 1;
  store->nplaces += 1;
  return 1;
}

int store_add_route(Store *store, int src, int dst, int minutes, const char *mode) {
  int slot = -1;
  int i = 0;
  for (i = 0; i < MAX_ROUTES; i += 1) {
    if (!store->routes[i].used) {
      slot = i;
      break;
    }
  }
  if (slot < 0) {
    return 0;
  }
  Route *route = &store->routes[slot];
  route->rid = store->next_rid;
  route->src = src;
  route->dst = dst;
  route->minutes = minutes;
  strcpy(route->mode, mode);
  route->used = 1;
  store->next_rid += 1;
  store->nroutes += 1;
  return route->rid;
}

void store_remove_place(Store *store, int pid) {
  int slot = store_find_place(store, pid);
  if (slot < 0) {
    return;
  }
  store->places[slot].used = 0;
  store->nplaces -= 1;
}

int store_degree(Store *store, int pid) {
  int total = 0;
  int i = 0;
  for (i = 0; i < MAX_ROUTES; i += 1) {
    if (!store->routes[i].used) {
      continue;
    }
    if (store->routes[i].src == pid || store->routes[i].dst == pid) {
      total += 1;
    }
  }
  return total;
}

int store_landmark_count(Store *store) {
  int total = 0;
  int i = 0;
  for (i = 0; i < MAX_PLACES; i += 1) {
    if (store->places[i].used && store->places[i].landmark == 1) {
      total += 1;
    }
  }
  return total;
}

int store_contact_count(Store *store) {
  int total = 0;
  int i = 0;
  for (i = 0; i < MAX_PLACES; i += 1) {
    if (store->places[i].used && store->places[i].contact > 0) {
      total += 1;
    }
  }
  return total;
}

int store_extra_place(Store *store) {
  return store->nplaces >= MAX_PLACES;
}

int store_extra_route(Store *store) {
  return store->nroutes >= MAX_ROUTES;
}

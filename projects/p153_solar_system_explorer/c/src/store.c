#include "app.h"

static int cmp_ids(const void *left, const void *right) {
  return strcmp((const char *)left, (const char *)right);
}

int store_index(Store *store, const char *bid) {
  for (int i = 0; i < store->count; i += 1) {
    if (strcmp(store->items[i].bid, bid) == 0) {
      return i;
    }
  }
  return -1;
}

Body *store_find(Store *store, const char *bid) {
  int index = store_index(store, bid);
  if (index < 0) {
    return NULL;
  }
  return &store->items[index];
}

int store_has(Store *store, const char *bid) {
  return store_index(store, bid) >= 0;
}

void store_insert(Store *store, const Body *body) {
  if (store->count >= MAX_BODIES) {
    return;
  }
  store->items[store->count] = *body;
  store->count += 1;
}

void store_remove(Store *store, const char *bid) {
  int index = store_index(store, bid);
  if (index < 0) {
    return;
  }
  for (int i = index; i + 1 < store->count; i += 1) {
    store->items[i] = store->items[i + 1];
  }
  store->count -= 1;
}

int store_children(Store *store, const char *bid, char out[][32], int max_out) {
  int found = 0;
  for (int i = 0; i < store->count; i += 1) {
    if (strcmp(store->items[i].parent, bid) == 0) {
      if (found < max_out) {
        strcpy(out[found], store->items[i].bid);
      }
      found += 1;
    }
  }
  if (found > max_out) {
    found = max_out;
  }
  qsort(out, (size_t)found, sizeof(out[0]), cmp_ids);
  return found;
}

int store_has_children(Store *store, const char *bid) {
  for (int i = 0; i < store->count; i += 1) {
    if (strcmp(store->items[i].parent, bid) == 0) {
      return 1;
    }
  }
  return 0;
}

int store_chain(Store *store, const char *bid, char out[][32], int max_out) {
  int count = 0;
  char cursor[32];
  strcpy(cursor, bid);
  int steps = 0;
  while (strcmp(cursor, "-") != 0 && steps < MAX_CHAIN) {
    if (count >= max_out) {
      return -1;
    }
    strcpy(out[count], cursor);
    count += 1;
    int index = store_index(store, cursor);
    if (index < 0) {
      return -1;
    }
    strcpy(cursor, store->items[index].parent);
    steps += 1;
  }
  if (count >= max_out) {
    return -1;
  }
  strcpy(out[count], "-");
  count += 1;
  return count;
}

int store_depth(Store *store, const char *bid) {
  char path[MAX_BODIES + 1][32];
  int count = store_chain(store, bid, path, MAX_BODIES);
  if (count < 0) {
    return 0;
  }
  return count - 1;
}

void body_row(const Body *body, char *out, size_t cap) {
  snprintf(out, cap, "%s %s %s %s %lld %lld %lld %lld",
           body->bid, body->name, body->kind, body->parent,
           body->orbit, body->radius, body->distance, body->discovered);
}

ll body_raw_field(const Body *body, const char *field) {
  if (strcmp(field, "orbit_days") == 0) {
    return body->orbit;
  }
  if (strcmp(field, "radius_km") == 0) {
    return body->radius;
  }
  if (strcmp(field, "distance_km") == 0) {
    return body->distance;
  }
  return body->discovered;
}

void body_set_text(Body *body, const char *field, const char *text) {
  if (strcmp(field, "name") == 0) {
    strcpy(body->name, text);
  } else if (strcmp(field, "kind") == 0) {
    strcpy(body->kind, text);
  } else {
    strcpy(body->parent, text);
  }
}

void body_set_num(Body *body, const char *field, ll value) {
  if (strcmp(field, "orbit_days") == 0) {
    body->orbit = value;
  } else if (strcmp(field, "radius_km") == 0) {
    body->radius = value;
  } else if (strcmp(field, "distance_km") == 0) {
    body->distance = value;
  } else {
    body->discovered = value;
  }
}

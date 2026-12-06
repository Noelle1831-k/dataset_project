#include "app.h"

void state_init(State *st) {
  memset(st, 0, sizeof(State));
  st->nrest = 0;
  st->ndish = 0;
  st->nmenu = 0;
}

Restaurant *find_rest(State *st, const char *rid) {
  for (int i = 0; i < st->nrest; i += 1) {
    if (strcmp(st->rest[i].id, rid) == 0) {
      return &st->rest[i];
    }
  }
  return NULL;
}

Dish *find_dish(State *st, const char *did) {
  for (int i = 0; i < st->ndish; i += 1) {
    if (strcmp(st->dish[i].id, did) == 0) {
      return &st->dish[i];
    }
  }
  return NULL;
}

Menu *find_menu(State *st, const char *mid) {
  for (int i = 0; i < st->nmenu; i += 1) {
    if (strcmp(st->menu[i].id, mid) == 0) {
      return &st->menu[i];
    }
  }
  return NULL;
}

Line *find_line(Menu *menu, const char *did) {
  for (int i = 0; i < menu->nlines; i += 1) {
    if (strcmp(menu->lines[i].did, did) == 0) {
      return &menu->lines[i];
    }
  }
  return NULL;
}

int menu_items(const Menu *menu) {
  int total = 0;
  for (int i = 0; i < menu->nlines; i += 1) {
    total += menu->lines[i].qty;
  }
  return total;
}

long long menu_subtotal(State *st, const Menu *menu) {
  long long total = 0;
  for (int i = 0; i < menu->nlines; i += 1) {
    Dish *dish = find_dish(st, menu->lines[i].did);
    if (dish != NULL) {
      total += (long long)dish->price * menu->lines[i].qty;
    }
  }
  return total;
}

int dish_count_of(State *st, const char *rid) {
  int total = 0;
  for (int i = 0; i < st->ndish; i += 1) {
    if (strcmp(st->dish[i].rid, rid) == 0) {
      total += 1;
    }
  }
  return total;
}

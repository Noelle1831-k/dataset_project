#include "app.h"

typedef struct {
  Dish *dish;
  int qty;
} ItemRow;

static int cmp_item(const void *left, const void *right) {
  const ItemRow *a = (const ItemRow *)left;
  const ItemRow *b = (const ItemRow *)right;
  if (a->dish->price != b->dish->price) {
    return (a->dish->price > b->dish->price) ? -1 : 1;
  }
  return strcmp(a->dish->id, b->dish->id);
}

int query_tag_count(State *st, const char *rid, const char *tag) {
  int count = 0;
  for (int i = 0; i < st->ndish; i += 1) {
    if (strcmp(st->dish[i].rid, rid) == 0 && strcmp(st->dish[i].tag, tag) == 0) {
      count += 1;
    }
  }
  return count;
}

static int build_rows(State *st, const Menu *menu, ItemRow *rows) {
  int used = 0;
  for (int i = 0; i < menu->nlines; i += 1) {
    Dish *dish = find_dish(st, menu->lines[i].did);
    if (dish == NULL) {
      continue;
    }
    rows[used].dish = dish;
    rows[used].qty = menu->lines[i].qty;
    used += 1;
  }
  if (used > 1) {
    qsort(rows, (size_t)used, sizeof(ItemRow), cmp_item);
  }
  return used;
}

static void render_menu(State *st, const Menu *menu) {
  ItemRow rows[MAX_LINE];
  int used = build_rows(st, menu, rows);
  int items = 0;
  long long subtotal = 0;
  for (int i = 0; i < used; i += 1) {
    Dish *dish = rows[i].dish;
    int qty = rows[i].qty;
    long long line_total = (long long)dish->price * qty;
    printf("ITEM %s %s %d %d %lld\n", dish->id, dish->name, qty, dish->price, line_total);
    items += qty;
    subtotal += line_total;
  }
  printf("TOTAL %s %s %d %d %lld\n", menu->id, menu->rid, used, items, subtotal);
}

void cmd_menu_show(State *st, History *hist, const Tokens *args) {
  (void)hist;
  if (args->count != 1) {
    emit_err("ARGS");
    return;
  }
  if (!valid_id(args->tok[0])) {
    emit_err("BAD_ID");
    return;
  }
  Menu *menu = find_menu(st, args->tok[0]);
  if (menu == NULL) {
    emit_err("NO_MENU");
    return;
  }
  render_menu(st, menu);
}

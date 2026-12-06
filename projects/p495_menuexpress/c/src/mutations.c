#include "app.h"

void cmd_add_restaurant(State *st, History *hist, const Tokens *args) {
  long long eta = 0;
  Restaurant *row = NULL;
  if (args->count != 3) {
    emit_err("ARGS");
    return;
  }
  const char *rid = args->tok[0];
  const char *name = args->tok[1];
  if (!valid_id(rid)) {
    emit_err("BAD_ID");
    return;
  }
  if (!valid_name(name)) {
    emit_err("BAD_NAME");
    return;
  }
  if (!parse_int(args->tok[2], &eta) || eta < 0 || eta > 86400000) {
    emit_err("BAD_NUM");
    return;
  }
  if (find_rest(st, rid) != NULL) {
    emit_err("DUP_RESTAURANT");
    return;
  }
  if (st->nrest >= MAX_REST) {
    emit_err("CAPACITY");
    return;
  }
  history_push(st, hist);
  row = &st->rest[st->nrest];
  memset(row, 0, sizeof(Restaurant));
  copy_field(row->id, sizeof(row->id), rid);
  copy_field(row->name, sizeof(row->name), name);
  row->eta = (int)eta;
  st->nrest += 1;
  printf("OK RESTAURANT %s %d\n", rid, st->nrest);
}

void cmd_add_dish(State *st, History *hist, const Tokens *args) {
  long long price = 0;
  long long prep = 0;
  long long cal = 0;
  Dish *row = NULL;
  if (args->count != 7) {
    emit_err("ARGS");
    return;
  }
  const char *rid = args->tok[0];
  const char *did = args->tok[1];
  const char *name = args->tok[2];
  const char *tag = args->tok[6];
  if (!valid_id(rid) || !valid_id(did)) {
    emit_err("BAD_ID");
    return;
  }
  if (!valid_name(name)) {
    emit_err("BAD_NAME");
    return;
  }
  if (!parse_int(args->tok[3], &price) || price < 1 || price > 1000000) {
    emit_err("BAD_NUM");
    return;
  }
  if (!parse_int(args->tok[4], &prep) || prep < 0 || prep > 14400000) {
    emit_err("BAD_NUM");
    return;
  }
  if (!parse_int(args->tok[5], &cal) || cal < 0 || cal > 5000) {
    emit_err("BAD_NUM");
    return;
  }
  if (!valid_tag(tag)) {
    emit_err("BAD_TAG");
    return;
  }
  if (find_rest(st, rid) == NULL) {
    emit_err("NO_RESTAURANT");
    return;
  }
  if (find_dish(st, did) != NULL) {
    emit_err("DUP_DISH");
    return;
  }
  if (st->ndish >= MAX_DISH) {
    emit_err("CAPACITY");
    return;
  }
  history_push(st, hist);
  row = &st->dish[st->ndish];
  memset(row, 0, sizeof(Dish));
  copy_field(row->id, sizeof(row->id), did);
  copy_field(row->rid, sizeof(row->rid), rid);
  copy_field(row->name, sizeof(row->name), name);
  row->price = (int)price;
  row->prep = (int)prep;
  row->cal = (int)cal;
  copy_field(row->tag, sizeof(row->tag), tag);
  st->ndish += 1;
  printf("OK DISH %s %s %d\n", did, rid, dish_count_of(st, rid));
}

void cmd_menu_add(State *st, History *hist, const Tokens *args) {
  long long qty = 0;
  long long wanted = 0;
  Menu *menu = NULL;
  Line *line = NULL;
  if (args->count != 4) {
    emit_err("ARGS");
    return;
  }
  const char *mid = args->tok[0];
  const char *rid = args->tok[1];
  const char *did = args->tok[2];
  if (!valid_id(mid) || !valid_id(rid) || !valid_id(did)) {
    emit_err("BAD_ID");
    return;
  }
  if (!parse_int(args->tok[3], &qty) || qty < 1 || qty > MAX_QTY) {
    emit_err("BAD_NUM");
    return;
  }
  if (find_rest(st, rid) == NULL) {
    emit_err("NO_RESTAURANT");
    return;
  }
  Dish *dish = find_dish(st, did);
  if (dish == NULL) {
    emit_err("NO_DISH");
    return;
  }
  if (strcmp(dish->rid, rid) != 0) {
    emit_err("DISH_MISMATCH");
    return;
  }
  menu = find_menu(st, mid);
  if (menu != NULL && strcmp(menu->rid, rid) != 0) {
    emit_err("MENU_CONFLICT");
    return;
  }
  if (menu == NULL && st->nmenu >= MAX_MENU) {
    emit_err("CAPACITY");
    return;
  }
  line = (menu == NULL) ? NULL : find_line(menu, did);
  if (line == NULL && menu != NULL && menu->nlines >= MAX_LINE) {
    emit_err("CAPACITY");
    return;
  }
  wanted = (line == NULL) ? qty : (long long)line->qty + qty;
  if (wanted > MAX_QTY) {
    wanted = MAX_QTY;
  }
  history_push(st, hist);
  if (menu == NULL) {
    menu = &st->menu[st->nmenu];
    memset(menu, 0, sizeof(Menu));
    copy_field(menu->id, sizeof(menu->id), mid);
    copy_field(menu->rid, sizeof(menu->rid), rid);
    st->nmenu += 1;
  }
  if (line == NULL) {
    line = &menu->lines[menu->nlines];
    memset(line, 0, sizeof(Line));
    copy_field(line->did, sizeof(line->did), did);
    line->qty = (int)wanted;
    menu->nlines += 1;
  } else {
    line->qty = (int)wanted;
  }
  printf("OK MENU %s %s %lld %d\n", mid, did, wanted, menu->nlines);
}

void cmd_menu_drop(State *st, History *hist, const Tokens *args) {
  int index = -1;
  if (args->count != 2) {
    emit_err("ARGS");
    return;
  }
  const char *mid = args->tok[0];
  const char *did = args->tok[1];
  if (!valid_id(mid) || !valid_id(did)) {
    emit_err("BAD_ID");
    return;
  }
  Menu *menu = find_menu(st, mid);
  if (menu == NULL) {
    emit_err("NO_MENU");
    return;
  }
  for (int i = 0; i < menu->nlines; i += 1) {
    if (strcmp(menu->lines[i].did, did) == 0) {
      index = i;
      break;
    }
  }
  if (index < 0) {
    emit_err("NO_LINE");
    return;
  }
  history_push(st, hist);
  for (int i = index; i + 1 < menu->nlines; i += 1) {
    menu->lines[i] = menu->lines[i + 1];
  }
  menu->nlines -= 1;
  printf("OK DROP %s %s %d\n", mid, did, menu->nlines);
}

void cmd_schedule(State *st, History *hist, const Tokens *args) {
  long long slot = 0;
  long long subtotal = 0;
  long long fee = 0;
  long long tax = 0;
  long long total = 0;
  long long prep = 0;
  long long ready = 0;
  int peak = 0;
  int delivery = 0;
  if (args->count != 3) {
    emit_err("ARGS");
    return;
  }
  const char *mid = args->tok[0];
  const char *mode = args->tok[1];
  if (!valid_id(mid)) {
    emit_err("BAD_ID");
    return;
  }
  if (!valid_mode(mode)) {
    emit_err("BAD_MODE");
    return;
  }
  if (!parse_int(args->tok[2], &slot) || slot < 0 || slot > 604800000) {
    emit_err("BAD_NUM");
    return;
  }
  Menu *menu = find_menu(st, mid);
  if (menu == NULL) {
    emit_err("NO_MENU");
    return;
  }
  if (menu->nlines == 0) {
    emit_err("EMPTY_MENU");
    return;
  }
  Restaurant *rest = find_rest(st, menu->rid);
  delivery = (strcmp(mode, "delivery") == 0) ? 1 : 0;
  subtotal = menu_subtotal(st, menu);
  if (delivery == 1) {
    fee = 300 + (subtotal * 5) / 100;
    if (fee > 900) {
      fee = 900;
    }
  }
  tax = (subtotal * 875) / 10000;
  total = subtotal + fee + tax;
  for (int i = 0; i < menu->nlines; i += 1) {
    Dish *dish = find_dish(st, menu->lines[i].did);
    if (dish != NULL && dish->prep > peak) {
      peak = dish->prep;
    }
  }
  prep = (long long)rest->eta + peak;
  if (delivery == 1) {
    prep += 600;
  }
  ready = slot + prep;
  history_push(st, hist);
  menu->has_sched = 1;
  copy_field(menu->mode, sizeof(menu->mode), mode);
  menu->slot = slot;
  menu->fee = fee;
  menu->tax = tax;
  menu->total = total;
  menu->prep = (int)prep;
  menu->ready = ready;
  printf("OK SCHEDULE %s %s %lld %lld %lld %lld %lld %lld\n",
         mid, mode, slot, fee, tax, total, prep, ready);
}

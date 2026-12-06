#include "app.h"

/* State transitions: catalog inserts, box creation, pick/drop, confirm, cancel. */

static const long long BP_TABLE[5] = {0, 0, 500, 800, 1000};
static const int PACK_MINUTES = 15;
static const int SLOT_MINUTES = 120;
static const int MAX_SLOTS = 6;

static Frame base_frame(const char *kind, int a, int b, int index) {
  Frame frame;
  memset(&frame, 0, sizeof(Frame));
  snprintf(frame.kind, sizeof(frame.kind), "%s", kind);
  frame.a = a;
  frame.b = b;
  frame.index = index;
  return frame;
}

const char *add_dish(State *state, const Tokens *toks) {
  if (!check_arity(toks, 6)) {
    return "ARGS";
  }
  long long dish_id = 0;
  if (!parse_int_token(toks->items[1], &dish_id)) {
    return "ARGS";
  }
  if (!in_range(dish_id, 1, MAX_ID)) {
    return "RANGE";
  }
  if (!is_valid_name(toks->items[2])) {
    return "ARGS";
  }
  long long prep = 0;
  long long price = 0;
  long long cals = 0;
  if (!parse_int_token(toks->items[3], &prep)) {
    return "ARGS";
  }
  if (!parse_int_token(toks->items[4], &price)) {
    return "ARGS";
  }
  if (!parse_int_token(toks->items[5], &cals)) {
    return "ARGS";
  }
  if (prep < 0 || prep > MAX_PREP) {
    return "RANGE";
  }
  if (price < 1 || price > MAX_PRICE) {
    return "RANGE";
  }
  if (cals < 0 || cals > MAX_CALS) {
    return "RANGE";
  }
  if (find_dish(state, dish_id) != NULL) {
    return "DUP_DISH";
  }
  if (!dish_capacity(state)) {
    return "CAP";
  }
  make_dish(state, (int)dish_id, toks->items[2], (int)prep, (int)price, (int)cals);
  Frame frame = base_frame("DISH", (int)dish_id, 0, -1);
  record_frame(state, &frame);
  return NULL;
}

const char *add_box(State *state, const Tokens *toks) {
  if (!check_arity(toks, 4)) {
    return "ARGS";
  }
  long long box_id = 0;
  if (!parse_int_token(toks->items[1], &box_id)) {
    return "ARGS";
  }
  if (box_id < 1 || box_id > MAX_ID) {
    return "RANGE";
  }
  if (!is_valid_name(toks->items[2])) {
    return "ARGS";
  }
  long long day = 0;
  if (!parse_int_token(toks->items[3], &day)) {
    return "ARGS";
  }
  if (day < 0 || day > MAX_DAY) {
    return "RANGE";
  }
  if (find_box(state, box_id) != NULL) {
    return "DUP_BOX";
  }
  if (!box_capacity(state)) {
    return "CAP";
  }
  make_box(state, (int)box_id, toks->items[2], (int)day);
  Frame frame = base_frame("BOX", (int)box_id, 0, -1);
  record_frame(state, &frame);
  return NULL;
}

const char *pick_dish(State *state, const Tokens *toks) {
  if (!check_arity(toks, 3)) {
    return "ARGS";
  }
  long long box_id = 0;
  long long dish_id = 0;
  if (!parse_int_token(toks->items[1], &box_id)) {
    return "ARGS";
  }
  if (!parse_int_token(toks->items[2], &dish_id)) {
    return "ARGS";
  }
  Box *box = find_box(state, box_id);
  if (box == NULL) {
    return "NOBOX";
  }
  if (find_dish(state, dish_id) == NULL) {
    return "NODISH";
  }
  if (box->status != STATUS_OPEN) {
    return "BOX_STATE";
  }
  if (pick_index(box, dish_id) >= 0) {
    return "DUP_PICK";
  }
  if (box->pick_count >= MAX_PICKS) {
    return "CAP";
  }
  int index = box->pick_count;
  box->picks[index] = (int)dish_id;
  box->pick_count += 1;
  Frame frame = base_frame("PICK", (int)box_id, (int)dish_id, index);
  record_frame(state, &frame);
  return NULL;
}

const char *drop_dish(State *state, const Tokens *toks) {
  if (!check_arity(toks, 3)) {
    return "ARGS";
  }
  long long box_id = 0;
  long long dish_id = 0;
  if (!parse_int_token(toks->items[1], &box_id)) {
    return "ARGS";
  }
  if (!parse_int_token(toks->items[2], &dish_id)) {
    return "ARGS";
  }
  Box *box = find_box(state, box_id);
  if (box == NULL) {
    return "NOBOX";
  }
  if (find_dish(state, dish_id) == NULL) {
    return "NODISH";
  }
  if (box->status != STATUS_OPEN) {
    return "BOX_STATE";
  }
  int index = pick_index(box, dish_id);
  if (index < 0) {
    return "NO_PICK";
  }
  int move = index;
  while (move + 1 < box->pick_count) {
    box->picks[move] = box->picks[move + 1];
    move += 1;
  }
  box->pick_count -= 1;
  Frame frame = base_frame("DROP", (int)box_id, (int)dish_id, index);
  record_frame(state, &frame);
  return NULL;
}

const char *confirm_box(State *state, const Tokens *toks) {
  if (!check_arity(toks, 2)) {
    return "ARGS";
  }
  long long box_id = 0;
  if (!parse_int_token(toks->items[1], &box_id)) {
    return "ARGS";
  }
  Box *box = find_box(state, box_id);
  if (box == NULL) {
    return "NOBOX";
  }
  if (box->status != STATUS_OPEN) {
    return "BOX_STATE";
  }
  int count = box->pick_count;
  if (count < 2) {
    return "TOOFEW";
  }
  long long subtotal = 0;
  long long prep_total = 0;
  int i = 0;
  while (i < count) {
    Dish *dish = find_dish(state, box->picks[i]);
    if (dish == NULL) {
      return "NODISH";
    }
    subtotal += dish->price;
    prep_total += dish->prep;
    i += 1;
  }
  long long basis = BP_TABLE[count];
  long long discount = (subtotal * basis) / 10000;
  long long total = subtotal - discount;
  long long effective = prep_total + PACK_MINUTES * count;
  long long slot = (effective + SLOT_MINUTES - 1) / SLOT_MINUTES;
  if (slot < 1) {
    slot = 1;
  }
  if (slot > MAX_SLOTS) {
    return "SLOT";
  }
  Frame frame = base_frame("CONFIRM", (int)box_id, 0, -1);
  frame.prev_status = box->status;
  frame.prev_subtotal = box->subtotal;
  frame.prev_total = box->total;
  frame.prev_slot = box->slot;
  record_frame(state, &frame);
  box->status = STATUS_CONFIRMED;
  box->subtotal = subtotal;
  box->total = total;
  box->prep = (int)prep_total;
  box->slot = (int)slot;
  return NULL;
}

const char *cancel_box(State *state, const Tokens *toks) {
  if (!check_arity(toks, 2)) {
    return "ARGS";
  }
  long long box_id = 0;
  if (!parse_int_token(toks->items[1], &box_id)) {
    return "ARGS";
  }
  Box *box = find_box(state, box_id);
  if (box == NULL) {
    return "NOBOX";
  }
  if (box->status != STATUS_CONFIRMED) {
    return "BOX_STATE";
  }
  Frame frame = base_frame("CANCEL", (int)box_id, 0, -1);
  frame.prev_status = box->status;
  frame.prev_subtotal = box->subtotal;
  frame.prev_total = box->total;
  frame.prev_slot = box->slot;
  record_frame(state, &frame);
  box->status = STATUS_CANCELLED;
  box->total = 0;
  return NULL;
}

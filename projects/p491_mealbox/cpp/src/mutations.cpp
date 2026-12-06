#include "app.hpp"

// State transitions: catalog inserts, box creation, pick/drop, confirm, cancel.

namespace {

const long long BP_TABLE[5] = {0, 0, 500, 800, 1000};
const int PACK_MINUTES = 15;
const int SLOT_MINUTES = 120;
const int MAX_SLOTS = 6;

Frame base_frame(const std::string &kind, int a, int b, int index) {
  Frame frame;
  frame.kind = kind;
  frame.a = a;
  frame.b = b;
  frame.index = index;
  frame.prev_status = 0;
  frame.prev_subtotal = 0;
  frame.prev_total = 0;
  frame.prev_slot = 0;
  return frame;
}

}  // namespace

std::string add_dish(State &state, const std::vector<std::string> &toks) {
  if (!check_arity(toks, 6)) {
    return "ARGS";
  }
  long long dish_id = 0;
  if (!parse_int_token(toks[1], dish_id)) {
    return "ARGS";
  }
  if (!in_range(dish_id, 1, MAX_ID)) {
    return "RANGE";
  }
  if (!is_valid_name(toks[2])) {
    return "ARGS";
  }
  long long prep = 0;
  long long price = 0;
  long long cals = 0;
  if (!parse_int_token(toks[3], prep)) {
    return "ARGS";
  }
  if (!parse_int_token(toks[4], price)) {
    return "ARGS";
  }
  if (!parse_int_token(toks[5], cals)) {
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
  Dish dish;
  dish.id = static_cast<int>(dish_id);
  dish.restaurant = toks[2];
  dish.prep = static_cast<int>(prep);
  dish.price = static_cast<int>(price);
  dish.cals = static_cast<int>(cals);
  state.dishes.push_back(dish);
  record_frame(state, base_frame("DISH", static_cast<int>(dish_id), 0, -1));
  return "";
}

std::string add_box(State &state, const std::vector<std::string> &toks) {
  if (!check_arity(toks, 4)) {
    return "ARGS";
  }
  long long box_id = 0;
  if (!parse_int_token(toks[1], box_id)) {
    return "ARGS";
  }
  if (box_id < 1 || box_id > MAX_ID) {
    return "RANGE";
  }
  if (!is_valid_name(toks[2])) {
    return "ARGS";
  }
  long long day = 0;
  if (!parse_int_token(toks[3], day)) {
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
  state.boxes.push_back(make_box(box_id, toks[2], day));
  record_frame(state, base_frame("BOX", static_cast<int>(box_id), 0, -1));
  return "";
}

std::string pick_dish(State &state, const std::vector<std::string> &toks) {
  if (!check_arity(toks, 3)) {
    return "ARGS";
  }
  long long box_id = 0;
  long long dish_id = 0;
  if (!parse_int_token(toks[1], box_id)) {
    return "ARGS";
  }
  if (!parse_int_token(toks[2], dish_id)) {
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
  if (pick_index(*box, dish_id) >= 0) {
    return "DUP_PICK";
  }
  if (static_cast<int>(box->picks.size()) >= MAX_PICKS) {
    return "CAP";
  }
  int index = static_cast<int>(box->picks.size());
  box->picks.push_back(static_cast<int>(dish_id));
  record_frame(state, base_frame("PICK", static_cast<int>(box_id),
                                 static_cast<int>(dish_id), index));
  return "";
}

std::string drop_dish(State &state, const std::vector<std::string> &toks) {
  if (!check_arity(toks, 3)) {
    return "ARGS";
  }
  long long box_id = 0;
  long long dish_id = 0;
  if (!parse_int_token(toks[1], box_id)) {
    return "ARGS";
  }
  if (!parse_int_token(toks[2], dish_id)) {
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
  int index = pick_index(*box, dish_id);
  if (index < 0) {
    return "NO_PICK";
  }
  box->picks.erase(box->picks.begin() + static_cast<long>(index));
  record_frame(state, base_frame("DROP", static_cast<int>(box_id),
                                 static_cast<int>(dish_id), index));
  return "";
}

std::string confirm_box(State &state, const std::vector<std::string> &toks) {
  if (!check_arity(toks, 2)) {
    return "ARGS";
  }
  long long box_id = 0;
  if (!parse_int_token(toks[1], box_id)) {
    return "ARGS";
  }
  Box *box = find_box(state, box_id);
  if (box == NULL) {
    return "NOBOX";
  }
  if (box->status != STATUS_OPEN) {
    return "BOX_STATE";
  }
  int count = static_cast<int>(box->picks.size());
  if (count < 2) {
    return "TOOFEW";
  }
  long long subtotal = 0;
  long long prep_total = 0;
  for (int i = 0; i < count; i += 1) {
    Dish *dish = find_dish(state, box->picks[static_cast<std::size_t>(i)]);
    if (dish == NULL) {
      return "NODISH";
    }
    subtotal += dish->price;
    prep_total += dish->prep;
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
  Frame frame = base_frame("CONFIRM", static_cast<int>(box_id), 0, -1);
  frame.prev_status = box->status;
  frame.prev_subtotal = box->subtotal;
  frame.prev_total = box->total;
  frame.prev_slot = box->slot;
  record_frame(state, frame);
  box->status = STATUS_CONFIRMED;
  box->subtotal = subtotal;
  box->total = total;
  box->prep = static_cast<int>(prep_total);
  box->slot = static_cast<int>(slot);
  return "";
}

std::string cancel_box(State &state, const std::vector<std::string> &toks) {
  if (!check_arity(toks, 2)) {
    return "ARGS";
  }
  long long box_id = 0;
  if (!parse_int_token(toks[1], box_id)) {
    return "ARGS";
  }
  Box *box = find_box(state, box_id);
  if (box == NULL) {
    return "NOBOX";
  }
  if (box->status != STATUS_CONFIRMED) {
    return "BOX_STATE";
  }
  Frame frame = base_frame("CANCEL", static_cast<int>(box_id), 0, -1);
  frame.prev_status = box->status;
  frame.prev_subtotal = box->subtotal;
  frame.prev_total = box->total;
  frame.prev_slot = box->slot;
  record_frame(state, frame);
  box->status = STATUS_CANCELLED;
  box->total = 0;
  return "";
}

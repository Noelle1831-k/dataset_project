"use strict";

// State transitions: catalog inserts, box creation, pick/drop, confirm, cancel.

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

const BP_TABLE = [0, 0, 500, 800, 1000];
const PACK_MINUTES = 15;
const SLOT_MINUTES = 120;
const MAX_SLOTS = 6;

function add_dish(state, toks) {
  if (!parser.check_arity(toks, 6)) {
    return "ARGS";
  }
  const dish_id = parser.parse_int(toks[1]);
  if (!parser.in_range(dish_id, 1, parser.MAX_ID)) {
    return dish_id === null ? "ARGS" : "RANGE";
  }
  if (!parser.is_name(toks[2])) {
    return "ARGS";
  }
  const prep = parser.parse_int(toks[3]);
  const price = parser.parse_int(toks[4]);
  const cals = parser.parse_int(toks[5]);
  if (prep === null || price === null || cals === null) {
    return "ARGS";
  }
  if (prep < 0 || prep > parser.MAX_PREP) {
    return "RANGE";
  }
  if (price < 1 || price > parser.MAX_PRICE) {
    return "RANGE";
  }
  if (cals < 0 || cals > parser.MAX_CALS) {
    return "RANGE";
  }
  if (store.find_dish(state, dish_id) !== null) {
    return "DUP_DISH";
  }
  if (!store.dish_capacity(state)) {
    return "CAP";
  }
  state.dishes.push(store.make_dish(dish_id, toks[2], prep, price, cals));
  history.record(state, { kind: "DISH", a: dish_id, b: 0, index: -1 });
  return null;
}

function add_box(state, toks) {
  if (!parser.check_arity(toks, 4)) {
    return "ARGS";
  }
  const box_id = parser.parse_int(toks[1]);
  if (box_id === null) {
    return "ARGS";
  }
  if (box_id < 1 || box_id > parser.MAX_ID) {
    return "RANGE";
  }
  if (!parser.is_name(toks[2])) {
    return "ARGS";
  }
  const day = parser.parse_int(toks[3]);
  if (day === null) {
    return "ARGS";
  }
  if (day < 0 || day > parser.MAX_DAY) {
    return "RANGE";
  }
  if (store.find_box(state, box_id) !== null) {
    return "DUP_BOX";
  }
  if (!store.box_capacity(state)) {
    return "CAP";
  }
  state.boxes.push(store.make_box(box_id, toks[2], day));
  history.record(state, { kind: "BOX", a: box_id, b: 0, index: -1 });
  return null;
}

function pick_dish(state, toks) {
  if (!parser.check_arity(toks, 3)) {
    return "ARGS";
  }
  const box_id = parser.parse_int(toks[1]);
  const dish_id = parser.parse_int(toks[2]);
  if (box_id === null || dish_id === null) {
    return "ARGS";
  }
  const box = store.find_box(state, box_id);
  if (box === null) {
    return "NOBOX";
  }
  if (store.find_dish(state, dish_id) === null) {
    return "NODISH";
  }
  if (box.status !== store.STATUS_OPEN) {
    return "BOX_STATE";
  }
  if (store.pick_index(box, dish_id) >= 0) {
    return "DUP_PICK";
  }
  if (box.picks.length >= store.MAX_PICKS) {
    return "CAP";
  }
  const index = box.picks.length;
  box.picks.push(dish_id);
  history.record(state, { kind: "PICK", a: box_id, b: dish_id, index: index });
  return null;
}

function drop_dish(state, toks) {
  if (!parser.check_arity(toks, 3)) {
    return "ARGS";
  }
  const box_id = parser.parse_int(toks[1]);
  const dish_id = parser.parse_int(toks[2]);
  if (box_id === null || dish_id === null) {
    return "ARGS";
  }
  const box = store.find_box(state, box_id);
  if (box === null) {
    return "NOBOX";
  }
  if (store.find_dish(state, dish_id) === null) {
    return "NODISH";
  }
  if (box.status !== store.STATUS_OPEN) {
    return "BOX_STATE";
  }
  const index = store.pick_index(box, dish_id);
  if (index < 0) {
    return "NO_PICK";
  }
  box.picks.splice(index, 1);
  history.record(state, { kind: "DROP", a: box_id, b: dish_id, index: index });
  return null;
}

function confirm_box(state, toks) {
  if (!parser.check_arity(toks, 2)) {
    return "ARGS";
  }
  const box_id = parser.parse_int(toks[1]);
  if (box_id === null) {
    return "ARGS";
  }
  const box = store.find_box(state, box_id);
  if (box === null) {
    return "NOBOX";
  }
  if (box.status !== store.STATUS_OPEN) {
    return "BOX_STATE";
  }
  const count = box.picks.length;
  if (count < 2) {
    return "TOOFEW";
  }
  let subtotal = 0;
  let prep_total = 0;
  for (let i = 0; i < box.picks.length; i += 1) {
    const dish = store.find_dish(state, box.picks[i]);
    if (dish === null) {
      return "NODISH";
    }
    subtotal += dish.price;
    prep_total += dish.prep;
  }
  const basis = BP_TABLE[count];
  const discount = Math.floor(subtotal * basis / 10000);
  const total = subtotal - discount;
  const effective = prep_total + PACK_MINUTES * count;
  let slot = Math.floor((effective + SLOT_MINUTES - 1) / SLOT_MINUTES);
  if (slot < 1) {
    slot = 1;
  }
  if (slot > MAX_SLOTS) {
    return "SLOT";
  }
  history.record(state, {
    kind: "CONFIRM",
    a: box_id,
    b: 0,
    index: -1,
    prev_status: box.status,
    prev_subtotal: box.subtotal,
    prev_total: box.total,
    prev_slot: box.slot,
  });
  box.status = store.STATUS_CONFIRMED;
  box.subtotal = subtotal;
  box.total = total;
  box.prep = prep_total;
  box.slot = slot;
  return null;
}

function cancel_box(state, toks) {
  if (!parser.check_arity(toks, 2)) {
    return "ARGS";
  }
  const box_id = parser.parse_int(toks[1]);
  if (box_id === null) {
    return "ARGS";
  }
  const box = store.find_box(state, box_id);
  if (box === null) {
    return "NOBOX";
  }
  if (box.status !== store.STATUS_CONFIRMED) {
    return "BOX_STATE";
  }
  history.record(state, {
    kind: "CANCEL",
    a: box_id,
    b: 0,
    index: -1,
    prev_status: box.status,
    prev_subtotal: box.subtotal,
    prev_total: box.total,
    prev_slot: box.slot,
  });
  box.status = store.STATUS_CANCELLED;
  box.total = 0;
  return null;
}

module.exports = {
  add_dish,
  add_box,
  pick_dish,
  drop_dish,
  confirm_box,
  cancel_box,
};

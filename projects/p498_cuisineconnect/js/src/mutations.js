// Create / customize / schedule / cancel state transitions with invariant checks.

const { CommandError } = require("./parser");
const {
  Dish,
  Restaurant,
  Order,
  MAX_CUSTOMS,
  MAX_LINES,
  MODES,
  CUSTOM_TABLE,
} = require("./store");

function add_restaurant(store, history, rid, name, capacity, prep) {
  if (rid in store.restaurants) {
    throw new CommandError("DUP");
  }
  store.restaurants[rid] = new Restaurant(rid, name, capacity, prep);
  history.push("RESTAURANT", rid, null);
  return rid;
}

function add_dish(store, history, did, rid, name, price, prep, diet) {
  if (did in store.dishes) {
    throw new CommandError("DUP");
  }
  if (!(rid in store.restaurants)) {
    throw new CommandError("NOTFOUND");
  }
  store.dishes[did] = new Dish(did, rid, name, price, prep, diet);
  history.push("DISH", did, null);
  return did;
}

function _resolve_lines(store, rid, pairs) {
  if (pairs.length < 1) {
    throw new CommandError("SYNTAX");
  }
  if (pairs.length > MAX_LINES) {
    throw new CommandError("LIMIT");
  }
  const seen = {};
  const lines = [];
  for (const pair of pairs) {
    const dishId = pair[0];
    if (seen[dishId]) {
      throw new CommandError("DUP");
    }
    seen[dishId] = true;
    const dish = store.dishes[dishId];
    if (dish === undefined) {
      throw new CommandError("NOTFOUND");
    }
    if (dish.rid !== rid) {
      throw new CommandError("ARG");
    }
    lines.push([dishId, pair[1]]);
  }
  return lines;
}

function _assert_capacity(store, rid, slot, skipOid) {
  if (slot === -1) {
    return;
  }
  const capacity = store.restaurants[rid].capacity;
  const load = store.slot_load(rid, slot, skipOid);
  if (load >= capacity) {
    throw new CommandError("CAPACITY");
  }
}

function add_order(store, history, oid, rid, slot, mode, pairs) {
  if (oid in store.orders) {
    throw new CommandError("DUP");
  }
  const restaurant = store.restaurants[rid];
  if (restaurant === undefined) {
    throw new CommandError("NOTFOUND");
  }
  if (!MODES.includes(mode)) {
    throw new CommandError("ARG");
  }
  const lines = _resolve_lines(store, rid, pairs);
  _assert_capacity(store, rid, slot, oid);
  const order = new Order(oid, rid, slot, mode, lines);
  order.status = slot === -1 ? "NEW" : "SCHEDULED";
  store.orders[oid] = order;
  history.push("ORDER", oid, null);
  return oid;
}

function apply_custom(store, history, oid, code) {
  const order = store.orders[oid];
  if (order === undefined) {
    throw new CommandError("NOTFOUND");
  }
  if (order.status === "CANCELED") {
    throw new CommandError("STATE");
  }
  if (!(code in CUSTOM_TABLE)) {
    throw new CommandError("ARG");
  }
  if (order.customs.includes(code)) {
    throw new CommandError("DUP");
  }
  if (order.customs.length >= MAX_CUSTOMS) {
    throw new CommandError("LIMIT");
  }
  history.push("CUSTOM", oid, order.copy());
  order.customs.push(code);
  if (order.status === "NEW") {
    order.status = "CUSTOMIZED";
  }
  return oid;
}

function schedule(store, history, oid, slot) {
  const order = store.orders[oid];
  if (order === undefined) {
    throw new CommandError("NOTFOUND");
  }
  if (order.status === "CANCELED") {
    throw new CommandError("STATE");
  }
  _assert_capacity(store, order.rid, slot, oid);
  history.push("SCHEDULE", oid, order.copy());
  order.slot = slot;
  if (slot === -1) {
    if (order.status === "SCHEDULED") {
      order.status = "NEW";
    }
  } else {
    order.status = "SCHEDULED";
  }
  return oid;
}

function cancel(store, history, oid) {
  const order = store.orders[oid];
  if (order === undefined) {
    throw new CommandError("NOTFOUND");
  }
  if (order.status === "CANCELED") {
    throw new CommandError("STATE");
  }
  history.push("DEL", oid, order.copy());
  order.status = "CANCELED";
  return oid;
}

module.exports = {
  add_restaurant,
  add_dish,
  add_order,
  apply_custom,
  schedule,
  cancel,
};

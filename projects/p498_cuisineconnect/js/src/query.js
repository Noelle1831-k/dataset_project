// Filtering, range scans and listing renderers for menus and order books.

const { CommandError } = require("./parser");
const {
  order_fee,
  order_prep,
  order_subtotal,
  order_total,
  order_units,
} = require("./store");

function _order_sort_key(order) {
  if (order.slot < 0) {
    return [1, 0, order.id];
  }
  return [0, order.slot, order.id];
}

function _compare(left, right) {
  for (let i = 0; i < 3; i += 1) {
    if (left[i] !== right[i]) {
      return left[i] - right[i];
    }
  }
  return 0;
}

function menu_report(store, rid) {
  if (!(rid in store.restaurants)) {
    throw new CommandError("NOTFOUND");
  }
  const dishes = store.sorted_dishes(rid);
  const lines = ["OK MENU " + rid + " " + dishes.length];
  for (const dish of dishes) {
    lines.push("DISH " + dish.id + " " + dish.rid + " " + dish.name + " " +
      dish.price + " " + dish.prep + " " + dish.diet);
  }
  return lines;
}

function orders_report(store, rid, status) {
  if (!(rid in store.restaurants)) {
    throw new CommandError("NOTFOUND");
  }
  const matches = [];
  for (const order of store.sorted_orders()) {
    if (order.rid !== rid) {
      continue;
    }
    if (status !== "ALL" && order.status !== status) {
      continue;
    }
    matches.push(order);
  }
  const keyed = matches.map((order) => [_order_sort_key(order), order]);
  keyed.sort((left, right) => _compare(left[0], right[0]));
  const lines = ["OK ORDERS " + rid + " " + keyed.length];
  for (const entry of keyed) {
    const order = entry[1];
    let customs = "-";
    if (order.customs.length > 0) {
      customs = order.customs.join(",");
    }
    lines.push("ORDER " + order.id + " " + order.slot + " " + order.mode + " " +
      order.status + " " + order_units(order) + " " +
      order_subtotal(store, order) + " " + order_fee(store, order) + " " +
      order_total(store, order) + " " + order_prep(store, order) + " " + customs);
  }
  return lines;
}

function dish_lookup(store, rid, did) {
  if (!(did in store.dishes)) {
    throw new CommandError("NOTFOUND");
  }
  const dish = store.dishes[did];
  if (dish.rid !== rid) {
    throw new CommandError("NOTFOUND");
  }
  return dish;
}

module.exports = { menu_report, orders_report, dish_lookup };

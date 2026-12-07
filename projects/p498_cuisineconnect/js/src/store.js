// Entity containers, lookup indexes and the integer pricing model.

const MAX_CUSTOMS = 3;
const MAX_LINES = 5;
const CUSTOM_TABLE = {
  EXTRA: [120, 4],
  LESS: [-80, -2],
  SPICY: [60, 1],
  NOSALT: [0, 0],
};
const DIETS = ["VEG", "VEGAN", "GF", "HALAL", "NONE"];
const MODES = ["DELIVERY", "PICKUP"];
const FEE_NUM = 15;
const FEE_DEN = 100;
const PREP_FLOOR = 5;

class Restaurant {
  constructor(rid, name, capacity, prep) {
    this.id = rid;
    this.name = name;
    this.capacity = capacity;
    this.prep = prep;
  }
}

class Dish {
  constructor(did, rid, name, price, prep, diet) {
    this.id = did;
    this.rid = rid;
    this.name = name;
    this.price = price;
    this.prep = prep;
    this.diet = diet;
  }
}

class Order {
  constructor(oid, rid, slot, mode, lines) {
    this.id = oid;
    this.rid = rid;
    this.slot = slot;
    this.mode = mode;
    this.lines = lines;
    this.customs = [];
    this.status = "NEW";
  }

  copy() {
    const clone = new Order(this.id, this.rid, this.slot, this.mode, []);
    for (const line of this.lines) {
      clone.lines.push([line[0], line[1]]);
    }
    clone.customs = this.customs.slice();
    clone.status = this.status;
    return clone;
  }
}

class Store {
  constructor() {
    this.restaurants = {};
    this.dishes = {};
    this.orders = {};
  }

  sorted_dishes(rid) {
    const ids = Object.keys(this.dishes).map(Number).sort((a, b) => a - b);
    return ids.filter((k) => this.dishes[k].rid === rid).map((k) => this.dishes[k]);
  }

  sorted_orders() {
    const ids = Object.keys(this.orders).map(Number).sort((a, b) => a - b);
    return ids.map((k) => this.orders[k]);
  }

  slot_load(rid, slot, skipOid) {
    let load = 0;
    for (const order of this.sorted_orders()) {
      if (order.id === skipOid) {
        continue;
      }
      if (order.rid !== rid || order.slot !== slot) {
        continue;
      }
      if (order.status === "CANCELED") {
        continue;
      }
      load += 1;
    }
    return load;
  }

  dish_revenue(rid) {
    const units = {};
    const money = {};
    for (const dish of this.sorted_dishes(rid)) {
      units[dish.id] = 0;
      money[dish.id] = 0;
    }
    for (const order of this.sorted_orders()) {
      if (order.rid !== rid || order.status === "CANCELED") {
        continue;
      }
      for (const line of order.lines) {
        if (!(line[0] in units)) {
          continue;
        }
        units[line[0]] += line[1];
      }
    }
    return [units, money];
  }
}

function order_units(order) {
  let total = 0;
  for (const line of order.lines) {
    total += line[1];
  }
  return total;
}

function custom_cents(order) {
  let cents = 0;
  for (const code of order.customs) {
    cents += CUSTOM_TABLE[code][0];
  }
  return cents;
}

function custom_prep(order) {
  let delta = 0;
  for (const code of order.customs) {
    delta += CUSTOM_TABLE[code][1];
  }
  return delta;
}

function order_subtotal(store, order) {
  let base = 0;
  for (const line of order.lines) {
    base += store.dishes[line[0]].price * line[1];
  }
  const value = base + custom_cents(order) * order_units(order);
  return value < 0 ? 0 : value;
}

function order_fee(store, order) {
  if (order.mode === "PICKUP") {
    return 0;
  }
  return Math.floor((order_subtotal(store, order) * FEE_NUM) / FEE_DEN);
}

function order_total(store, order) {
  return order_subtotal(store, order) + order_fee(store, order);
}

function order_prep(store, order) {
  let worst = 0;
  for (const line of order.lines) {
    if (store.dishes[line[0]].prep > worst) {
      worst = store.dishes[line[0]].prep;
    }
  }
  const value = worst + custom_prep(order);
  return value < PREP_FLOOR ? PREP_FLOOR : value;
}

module.exports = {
  MAX_CUSTOMS,
  MAX_LINES,
  CUSTOM_TABLE,
  DIETS,
  MODES,
  FEE_NUM,
  FEE_DEN,
  PREP_FLOOR,
  Restaurant,
  Dish,
  Order,
  Store,
  order_units,
  custom_cents,
  custom_prep,
  order_subtotal,
  order_fee,
  order_total,
  order_prep,
};

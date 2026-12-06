"use strict";

const KIND_LABEL = {
  RESTAURANT: "RESTAURANT",
  DISH: "DISH",
  USER: "USER",
  ORDER: "ORDER",
  CANCEL: "CANCEL"
};

class History {
  constructor() {
    this.entries = [];
  }

  record(kind, ident, payload) {
    this.entries.push({ kind: kind, id: ident, payload: payload === undefined ? null : payload });
  }

  size() {
    return this.entries.length;
  }

  undo(store) {
    if (this.entries.length === 0) {
      return { err: "EMPTY_HISTORY", line: "" };
    }
    const entry = this.entries[this.entries.length - 1];
    const kind = entry.kind;
    if (kind === "RESTAURANT") {
      for (const dish of store.dishes) {
        if (dish.rid === entry.id) {
          return { err: "UNDO_BLOCKED", line: "" };
        }
      }
      const house = store.restaurant(entry.id);
      if (house === null) {
        return { err: "UNDO_BLOCKED", line: "" };
      }
      const at = store.restaurants.indexOf(house);
      store.restaurants.splice(at, 1);
    } else if (kind === "DISH") {
      if (store.ordersOfDish(entry.id).length > 0) {
        return { err: "UNDO_BLOCKED", line: "" };
      }
      const dish = store.dish(entry.id);
      if (dish === null) {
        return { err: "UNDO_BLOCKED", line: "" };
      }
      const at = store.dishes.indexOf(dish);
      store.dishes.splice(at, 1);
    } else if (kind === "USER") {
      if (store.ordersOfUser(entry.id).length > 0) {
        return { err: "UNDO_BLOCKED", line: "" };
      }
      const user = store.user(entry.id);
      if (user === null) {
        return { err: "UNDO_BLOCKED", line: "" };
      }
      const at = store.users.indexOf(user);
      store.users.splice(at, 1);
    } else if (kind === "ORDER") {
      if (store.order(entry.id) === null) {
        return { err: "UNDO_BLOCKED", line: "" };
      }
      store.dropOrder(entry.id);
    } else if (kind === "CANCEL") {
      const record = entry.payload;
      if (record === null) {
        return { err: "UNDO_BLOCKED", line: "" };
      }
      const house = store.restaurant(record.rid);
      if (house !== null && store.activeAt(record.rid) >= house.capacity) {
        return { err: "UNDO_BLOCKED", line: "" };
      }
      store.orders.push(record);
    } else {
      return { err: "UNDO_BLOCKED", line: "" };
    }
    this.entries.pop();
    return { err: null, line: "OK UNDO " + KIND_LABEL[kind] + " " + entry.id };
  }
}

module.exports = { History };

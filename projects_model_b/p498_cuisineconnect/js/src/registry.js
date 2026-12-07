"use strict";
const { DomainError } = require("./domain");
function createRegistry() {
  const dishes = Object.create(null);
  const orders = Object.create(null);
  const has = (obj, key) => Object.prototype.hasOwnProperty.call(obj, key);
  return {
    dishes, orders,
    addDish(dish) {
      if (has(dishes, dish.did)) throw new DomainError("DUP_ID");
      dishes[dish.did] = dish;
    },
    addOrder(order) {
      if (has(orders, order.oid)) throw new DomainError("DUP_ID");
      if (!has(dishes, order.did)) throw new DomainError("NOT_FOUND");
      orders[order.oid] = order;
    },
    getDish(did) {
      if (!has(dishes, did)) throw new DomainError("NOT_FOUND");
      return dishes[did];
    },
    getOrder(oid) {
      if (!has(orders, oid)) throw new DomainError("NOT_FOUND");
      return orders[oid];
    },
    putOrder(order) {
      if (!has(orders, order.oid)) throw new DomainError("NOT_FOUND");
      orders[order.oid] = order;
    },
    dishList() { return Object.keys(dishes).sort().map((key) => dishes[key]); },
    orderList() { return Object.keys(orders).sort().map((key) => orders[key]); },
    activeOrders() { return this.orderList().filter((order) => order.status === "active"); },
    counts() {
      const active = this.activeOrders().length;
      const total = Object.keys(orders).length;
      return { dishes: Object.keys(dishes).length, orders: total, active, cancelled: total - active };
    },
    snapshot() { return { dishes: { ...dishes }, orders: { ...orders } }; },
    restore(state) {
      Object.keys(dishes).forEach((key) => delete dishes[key]);
      Object.keys(orders).forEach((key) => delete orders[key]);
      Object.assign(dishes, state.dishes);
      Object.assign(orders, state.orders);
    },
  };
}
module.exports = { createRegistry };

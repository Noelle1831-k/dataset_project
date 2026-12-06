"use strict";

const { checkInt, checkMode, validToken } = require("./parser");

const DELIVERY_FEE = 250;
const DELIVERY_FREE_LIMIT = 2000;

function addRestaurant(store, tokens) {
  if (!validToken(tokens[1]) || !validToken(tokens[2]) || !validToken(tokens[3])) {
    return { err: "BAD_ID", line: "", payload: null };
  }
  const rating = checkInt(tokens[4], 0, 5000);
  if (rating.err !== null) {
    return { err: rating.err, line: "", payload: null };
  }
  const capacity = checkInt(tokens[5], 1, 999);
  if (capacity.err !== null) {
    return { err: capacity.err, line: "", payload: null };
  }
  if (store.restaurant(tokens[1]) !== null) {
    return { err: "DUP", line: "", payload: null };
  }
  store.restaurants.push({
    rid: tokens[1],
    name: tokens[2],
    cuisine: tokens[3],
    ratingBp: rating.value,
    capacity: capacity.value
  });
  return { err: null, line: "OK RESTAURANT " + tokens[1], payload: null };
}

function addDish(store, tokens) {
  if (!validToken(tokens[1]) || !validToken(tokens[2]) || !validToken(tokens[3])) {
    return { err: "BAD_ID", line: "", payload: null };
  }
  const price = checkInt(tokens[4], 1, 99999);
  if (price.err !== null) {
    return { err: price.err, line: "", payload: null };
  }
  const prep = checkInt(tokens[5], 1, 600);
  if (prep.err !== null) {
    return { err: prep.err, line: "", payload: null };
  }
  const score = checkInt(tokens[6], 0, 100);
  if (score.err !== null) {
    return { err: score.err, line: "", payload: null };
  }
  if (store.dish(tokens[1]) !== null) {
    return { err: "DUP", line: "", payload: null };
  }
  if (store.restaurant(tokens[2]) === null) {
    return { err: "NO_RESTAURANT", line: "", payload: null };
  }
  store.dishes.push({
    did: tokens[1],
    rid: tokens[2],
    name: tokens[3],
    price: price.value,
    score: score.value,
    prep: prep.value
  });
  return { err: null, line: "OK DISH " + tokens[1], payload: null };
}

function addUser(store, tokens) {
  if (!validToken(tokens[1]) || !validToken(tokens[2]) || !validToken(tokens[3])) {
    return { err: "BAD_ID", line: "", payload: null };
  }
  const budget = checkInt(tokens[4], 0, 1000000);
  if (budget.err !== null) {
    return { err: budget.err, line: "", payload: null };
  }
  if (store.user(tokens[1]) !== null) {
    return { err: "DUP", line: "", payload: null };
  }
  store.users.push({
    uid: tokens[1],
    name: tokens[2],
    cuisine: tokens[3],
    budget: budget.value
  });
  return { err: null, line: "OK USER " + tokens[1], payload: null };
}

function placeOrder(store, tokens) {
  if (!validToken(tokens[1]) || !validToken(tokens[2]) || !validToken(tokens[3])) {
    return { err: "BAD_ID", line: "", payload: null };
  }
  const qty = checkInt(tokens[4], 1, 99);
  if (qty.err !== null) {
    return { err: qty.err, line: "", payload: null };
  }
  const mode = checkMode(tokens[5]);
  if (mode === null) {
    return { err: "BAD_NUM", line: "", payload: null };
  }
  if (store.order(tokens[1]) !== null) {
    return { err: "DUP", line: "", payload: null };
  }
  const user = store.user(tokens[2]);
  if (user === null) {
    return { err: "NO_USER", line: "", payload: null };
  }
  const dish = store.dish(tokens[3]);
  if (dish === null) {
    return { err: "NO_DISH", line: "", payload: null };
  }
  const house = store.restaurant(dish.rid);
  if (house === null) {
    return { err: "NO_RESTAURANT", line: "", payload: null };
  }
  if (store.activeAt(house.rid) >= house.capacity) {
    return { err: "CAPACITY", line: "", payload: null };
  }
  const subtotal = dish.price * qty.value;
  let fee = 0;
  if (mode === "DELIVERY") {
    fee = subtotal < DELIVERY_FREE_LIMIT ? DELIVERY_FEE : 0;
  }
  const record = {
    oid: tokens[1],
    uid: user.uid,
    did: dish.did,
    rid: house.rid,
    qty: qty.value,
    mode: mode,
    subtotal: subtotal,
    fee: fee,
    total: subtotal + fee
  };
  store.orders.push(record);
  store.ordersPlaced += 1;
  const line = "OK ORDER " + record.oid + " " + subtotal + " " + fee + " " + record.total;
  return { err: null, line: line, payload: record };
}

function cancelOrder(store, tokens) {
  if (!validToken(tokens[1])) {
    return { err: "BAD_ID", line: "", payload: null };
  }
  const record = store.order(tokens[1]);
  if (record === null) {
    return { err: "NO_ORDER", line: "", payload: null };
  }
  store.dropOrder(record.oid);
  store.ordersCancelled += 1;
  return { err: null, line: "OK CANCEL " + record.oid + " " + record.total, payload: record };
}

module.exports = { addRestaurant, addDish, addUser, placeOrder, cancelOrder };

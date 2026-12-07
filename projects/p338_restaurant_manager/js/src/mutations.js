"use strict";

const parser = require("./parser");
const store = require("./store");

function addDish(state, args) {
  if (args.length !== 4) {
    return "ERR SYNTAX";
  }
  const name = parser.parseName(args[0]);
  const price = parser.parseInteger(args[1]);
  const units = parser.parseInteger(args[2]);
  const prep = parser.parseInteger(args[3]);
  if (name === null || price === null || units === null || prep === null) {
    return "ERR SYNTAX";
  }
  if (price < 1 || price > 100000 || units < 1 || units > 100 || prep < 1 || prep > 600) {
    return "ERR ARG";
  }
  let dish = store.findDish(state, name);
  if (dish === null) {
    if (state.dishes.length >= store.MAX_DISHES) {
      return "ERR LIMIT";
    }
    dish = { name, price, units, prep_ms: prep, plates: 0, revenue: 0, cost: 0 };
    state.dishes.push(dish);
  } else {
    dish.price = price;
    dish.units = units;
    dish.prep_ms = prep;
  }
  return "OK DISH " + name;
}

function addStaff(state, args) {
  if (args.length !== 3) {
    return "ERR SYNTAX";
  }
  const staffId = parser.parseInteger(args[0]);
  const skill = parser.parseInteger(args[1]);
  const wage = parser.parseInteger(args[2]);
  if (staffId === null || skill === null || wage === null) {
    return "ERR SYNTAX";
  }
  if (staffId < 1 || staffId > 9999 || skill < 0 || skill > 100 || wage < 0 || wage > 100000) {
    return "ERR ARG";
  }
  let member = store.findStaff(state, staffId);
  if (member === null) {
    if (state.staff.length >= store.MAX_STAFF) {
      return "ERR LIMIT";
    }
    member = { id: staffId, skill, wage };
    state.staff.push(member);
  } else {
    member.skill = skill;
    member.wage = wage;
  }
  return "OK STAFF " + staffId;
}

function buy(state, args) {
  if (args.length !== 1) {
    return "ERR SYNTAX";
  }
  const qty = parser.parseInteger(args[0]);
  if (qty === null) {
    return "ERR SYNTAX";
  }
  if (qty < 1 || qty > 1000) {
    return "ERR ARG";
  }
  const total = qty * store.UNIT_COST;
  if (state.cash < total) {
    return "ERR CASH";
  }
  state.cash -= total;
  state.stock += qty;
  return "OK BUY " + qty + " " + state.stock;
}

function serve(state, args) {
  if (args.length !== 2) {
    return "ERR SYNTAX";
  }
  const name = parser.parseName(args[0]);
  const plates = parser.parseInteger(args[1]);
  if (name === null || plates === null) {
    return "ERR SYNTAX";
  }
  if (plates < 1 || plates > 50) {
    return "ERR ARG";
  }
  const dish = store.findDish(state, name);
  if (dish === null) {
    return "ERR NO_DISH";
  }
  const need = dish.units * plates;
  if (need > state.stock) {
    return "ERR STOCK";
  }
  if (dish.prep_ms * plates > store.totalCapacity(state)) {
    return "ERR CAPACITY";
  }
  const revenue = dish.price * plates;
  const cost = need * store.UNIT_COST;
  state.stock -= need;
  state.cash += revenue;
  state.revenue += revenue;
  state.plates += plates;
  state.cost += cost;
  dish.plates += plates;
  dish.revenue += revenue;
  dish.cost += cost;
  return "OK SERVE " + name + " " + plates + " " + revenue;
}

function dropDish(state, args) {
  if (args.length !== 1) {
    return "ERR SYNTAX";
  }
  const name = parser.parseName(args[0]);
  if (name === null) {
    return "ERR SYNTAX";
  }
  let index = -1;
  for (let i = 0; i < state.dishes.length; i += 1) {
    if (state.dishes[i].name === name) {
      index = i;
      break;
    }
  }
  if (index < 0) {
    return "ERR NO_DISH";
  }
  state.dishes.splice(index, 1);
  return "OK DROP " + name;
}

function closeTick(state) {
  const wages = store.totalWages(state);
  if (wages > state.cash) {
    return "ERR CASH";
  }
  state.cash -= wages;
  state.stock -= Math.floor(state.stock / 10);
  state.tick += 1;
  return "OK STEP " + state.tick + " " + state.stock;
}

module.exports = { addDish, addStaff, buy, serve, dropDish, closeTick };

"use strict";

const { ERR_CAPACITY, ERR_NOTFOUND } = require("./parser");
const { Item } = require("./store");

const ADD_KIND = 1;
const UPDATE_KIND = 2;
const DEL_KIND = 3;

function itemCost(sets, reps, load) {
  return Math.floor((sets * reps * (50 + load)) / 100);
}

function addItem(store, history, name, sets, reps, load) {
  const cost = itemCost(sets, reps, load);
  if (store.usedCost() + cost > store.capacity) {
    return ERR_CAPACITY;
  }
  const item = new Item(store.nextId, name, sets, reps, load);
  store.nextId = store.nextId + 1;
  store.items.push(item);
  history.record(ADD_KIND, item.itemId, name, sets, reps, load);
  return "OK ADD " + item.itemId;
}

function updateItem(store, history, itemId, sets, reps, load) {
  const item = store.find(itemId);
  if (item === null) {
    return ERR_NOTFOUND;
  }
  const newCost = itemCost(sets, reps, load);
  const projected = store.usedCost() - item.cost() + newCost;
  if (projected > store.capacity) {
    return ERR_CAPACITY;
  }
  history.record(UPDATE_KIND, itemId, item.name, item.sets, item.reps, item.load);
  item.sets = sets;
  item.reps = reps;
  item.load = load;
  return "OK UPDATE " + itemId;
}

function deleteItem(store, history, itemId) {
  const pos = store.indexOf(itemId);
  if (pos < 0) {
    return ERR_NOTFOUND;
  }
  const item = store.removeAt(pos);
  history.record(DEL_KIND, item.itemId, item.name, item.sets, item.reps, item.load);
  return "OK DEL " + itemId;
}

function applyMutation(store, history, verb, args) {
  if (verb === "ADD") {
    return addItem(store, history, args[0], args[1], args[2], args[3]);
  }
  if (verb === "UPDATE") {
    return updateItem(store, history, args[0], args[1], args[2], args[3]);
  }
  return deleteItem(store, history, args[0]);
}

module.exports = { ADD_KIND, UPDATE_KIND, DEL_KIND, itemCost, addItem, updateItem, deleteItem, applyMutation };

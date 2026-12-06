"use strict";

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

function handleListAdd(tokens) {
  if (tokens.length !== 4) {
    console.log("ERR ARG");
    return;
  }
  const listId = parser.requireInt(tokens[1], 1, 1000000);
  if (listId === null) {
    return;
  }
  if (!parser.validWord(tokens[2], 24)) {
    console.log("ERR NAME");
    return;
  }
  const capacity = parser.parseCapacity(tokens[3]);
  if (capacity === null) {
    return;
  }
  if (store.findList(listId) !== null) {
    console.log("ERR LIST_EXISTS");
    return;
  }
  if (store.db.lists.length >= store.MAX_LISTS) {
    console.log("ERR CAPACITY");
    return;
  }
  store.addList(listId, tokens[2], capacity);
  history.pushListAdd(listId);
  console.log("OK LIST " + listId + " " + capacity);
}

function handleItemAdd(tokens) {
  if (tokens.length !== 9) {
    console.log("ERR ARG");
    return;
  }
  const itemId = parser.requireInt(tokens[1], 1, 1000000);
  if (itemId === null) {
    return;
  }
  const listId = parser.requireInt(tokens[2], 1, 1000000);
  if (listId === null) {
    return;
  }
  if (!parser.validWord(tokens[3], 24)) {
    console.log("ERR NAME");
    return;
  }
  if (!parser.validWord(tokens[4], 16)) {
    console.log("ERR NAME");
    return;
  }
  const qty = parser.requireInt(tokens[5], 1, 999);
  if (qty === null) {
    return;
  }
  const price = parser.requireInt(tokens[6], 0, 100000000);
  if (price === null) {
    return;
  }
  const zone = parser.parseZone(tokens[7]);
  if (zone === null) {
    return;
  }
  const priority = parser.parsePriority(tokens[8]);
  if (priority === null) {
    return;
  }
  const target = store.findList(listId);
  if (target === null) {
    console.log("ERR NO_LIST");
    return;
  }
  if (store.findItem(itemId) !== null) {
    console.log("ERR ITEM_EXISTS");
    return;
  }
  if (store.countInList(listId) >= target.capacity) {
    console.log("ERR CAPACITY");
    return;
  }
  const item = store.makeItem(itemId, listId, tokens[3], tokens[4], qty, price, zone, priority, 0);
  store.addItem(item);
  history.pushItemAdd(itemId);
  console.log("OK ITEM " + itemId + " " + listId);
}

function handleItemUpdate(tokens) {
  if (tokens.length !== 5) {
    console.log("ERR ARG");
    return;
  }
  const itemId = parser.requireInt(tokens[1], 1, 1000000);
  if (itemId === null) {
    return;
  }
  const qty = parser.requireInt(tokens[2], 1, 999);
  if (qty === null) {
    return;
  }
  const price = parser.requireInt(tokens[3], 0, 100000000);
  if (price === null) {
    return;
  }
  const priority = parser.parsePriority(tokens[4]);
  if (priority === null) {
    return;
  }
  const item = store.findItem(itemId);
  if (item === null) {
    console.log("ERR NO_ITEM");
    return;
  }
  history.pushItemUpdate(item);
  item.qty = qty;
  item.price = price;
  item.priority = priority;
  console.log("OK UPDATE " + itemId + " " + qty + " " + price + " " + priority);
}

function handleItemRemove(tokens) {
  if (tokens.length !== 2) {
    console.log("ERR ARG");
    return;
  }
  const itemId = parser.requireInt(tokens[1], 1, 1000000);
  if (itemId === null) {
    return;
  }
  const item = store.findItem(itemId);
  if (item === null) {
    console.log("ERR NO_ITEM");
    return;
  }
  history.pushItemRemove(item);
  store.removeItem(itemId);
  console.log("OK REMOVE " + itemId);
}

function handleCheck(tokens) {
  if (tokens.length !== 2) {
    console.log("ERR ARG");
    return;
  }
  const itemId = parser.requireInt(tokens[1], 1, 1000000);
  if (itemId === null) {
    return;
  }
  const item = store.findItem(itemId);
  if (item === null) {
    console.log("ERR NO_ITEM");
    return;
  }
  if (item.done === 1) {
    console.log("ERR ALREADY_DONE");
    return;
  }
  item.done = 1;
  history.pushCheck(itemId);
  console.log("OK CHECK " + itemId);
}

module.exports = {
  handleListAdd,
  handleItemAdd,
  handleItemUpdate,
  handleItemRemove,
  handleCheck,
};

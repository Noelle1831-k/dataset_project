"use strict";

const { parseMoney, validCategory, validId, validName } = require("./parser");
const { Product } = require("./store");

function addProduct(store, undoStack, args) {
  if (args.length !== 4 && args.length !== 5) {
    return "ERR ARGS";
  }
  const pid = args[0];
  const name = args[1];
  const category = args.length === 5 ? args[4] : "general";
  if (!validId(pid) || !validName(name) || !validCategory(category)) {
    return "ERR ARGS";
  }
  const revenue = parseMoney(args[2], 1);
  const cost = parseMoney(args[3], 0);
  if (revenue === null || cost === null) {
    return "ERR ARGS";
  }
  if (store.get(pid) !== null) {
    return "ERR DUP";
  }
  const product = new Product(pid, name, revenue, cost, category);
  store.add(product);
  undoStack.record("ADD", product.snapshot());
  return "OK ADD " + pid + " " + product.margin();
}

function updateProduct(store, undoStack, args) {
  if (args.length !== 3) {
    return "ERR ARGS";
  }
  const pid = args[0];
  if (!validId(pid)) {
    return "ERR ARGS";
  }
  const revenue = parseMoney(args[1], 1);
  const cost = parseMoney(args[2], 0);
  if (revenue === null || cost === null) {
    return "ERR ARGS";
  }
  const old = store.get(pid);
  if (old === null) {
    return "ERR NOTFOUND";
  }
  undoStack.record("UPDATE", old.snapshot());
  const product = new Product(pid, old.name, revenue, cost, old.category);
  store.replace(product.snapshot());
  return "OK UPDATE " + pid + " " + product.margin();
}

function deleteProduct(store, undoStack, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const pid = args[0];
  if (!validId(pid)) {
    return "ERR ARGS";
  }
  const removed = store.remove(pid);
  if (removed === null) {
    return "ERR NOTFOUND";
  }
  undoStack.record("DELETE", removed.snapshot());
  return "OK DELETE " + pid;
}

module.exports = { addProduct, updateProduct, deleteProduct };

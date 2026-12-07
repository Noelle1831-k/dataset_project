"use strict";

const parser = require("./parser");
const history = require("./history");
const storeMod = require("./store");

function addStroke(store, args) {
  const [item, err] = parser.parseStroke(args);
  if (err !== null) {
    return [err];
  }
  if (storeMod.findItem(store, item.id) !== null) {
    return ["ERR DUPLICATE"];
  }
  storeMod.insertItem(store, item);
  history.record(store, "ADD", item.id, item);
  return ["OK STROKE " + item.id];
}

function modifyStroke(store, args) {
  const [ident, value, err] = parser.parseModify(args);
  if (err !== null) {
    return [err];
  }
  const item = storeMod.findItem(store, ident);
  if (item === null) {
    return ["ERR NOTFOUND"];
  }
  if (item[args[1]] === value) {
    return ["OK MODIFY " + ident];
  }
  const previous = storeMod.copyItem(item);
  item[args[1]] = value;
  history.record(store, "UPDATE", ident, previous);
  return ["OK MODIFY " + ident];
}

function deleteStroke(store, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const ident = args[0];
  if (!parser.validId(ident)) {
    return ["ERR ID"];
  }
  const item = storeMod.findItem(store, ident);
  if (item === null) {
    return ["ERR NOTFOUND"];
  }
  const previous = storeMod.copyItem(item);
  storeMod.removeItem(store, ident);
  history.record(store, "DELETE", ident, previous);
  return ["OK DELETE " + ident];
}

module.exports = { addStroke, modifyStroke, deleteStroke };

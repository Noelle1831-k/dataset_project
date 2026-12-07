"use strict";

const parser = require("./parser");
const storeLib = require("./store");
const ranking = require("./ranking");

const ERR_SYNTAX = "ERR SYNTAX";
const ERR_ARG = "ERR ARG";
const ERR_DUP = "ERR DUP_ID";
const ERR_MISS = "ERR NOT_FOUND";
const ERR_CAP = "ERR CAPACITY";

function addItem(store, args) {
  if (args.length !== 5) {
    return [ERR_SYNTAX];
  }
  const id = parser.parseId(args[0]);
  if (id === null) {
    return [ERR_ARG];
  }
  const hue = parser.parseIntStrict(args[1]);
  const sat = parser.parseIntStrict(args[2]);
  const bri = parser.parseIntStrict(args[3]);
  if (!parser.inRange(hue, 0, 359)) {
    return [ERR_ARG];
  }
  if (!parser.inRange(sat, 0, 1000) || !parser.inRange(bri, 0, 1000)) {
    return [ERR_ARG];
  }
  if (storeLib.hasItem(store, id)) {
    return [ERR_DUP];
  }
  if (!storeLib.canAdd(store)) {
    return [ERR_CAP];
  }
  const name = parser.parseName(args[4]);
  if (name === null) {
    return [ERR_ARG];
  }
  const item = { id: id, hue: hue, sat: sat, bri: bri, name: name };
  storeLib.insertItem(store, item);
  storeLib.pushHistory(store, {
    op: "ADD", id: id, prev: null, next: storeLib.cloneItem(item)
  });
  return ["OK ADD " + id + " " + ranking.scoreOf(item)];
}

function setItem(store, args) {
  if (args.length !== 3) {
    return [ERR_SYNTAX];
  }
  const id = parser.parseId(args[0]);
  if (id === null) {
    return [ERR_ARG];
  }
  const field = parser.parseField(args[1]);
  if (field === null) {
    return [ERR_ARG];
  }
  const item = storeLib.getItem(store, id);
  if (item === null) {
    return [ERR_MISS];
  }
  const prev = storeLib.cloneItem(item);
  let textValue = "";
  if (field === "name") {
    const name = parser.parseName(args[2]);
    if (name === null) {
      return [ERR_ARG];
    }
    item.name = name;
    textValue = name;
  } else {
    const value = parser.parseIntStrict(args[2]);
    const limit = field === "hue" ? 359 : 1000;
    if (!parser.inRange(value, 0, limit)) {
      return [ERR_ARG];
    }
    item[field] = value;
    textValue = String(value);
  }
  storeLib.pushHistory(store, {
    op: "SET", id: id, prev: prev, next: storeLib.cloneItem(item)
  });
  return ["OK SET " + id + " " + field + " " + textValue + " " + ranking.scoreOf(item)];
}

function delItem(store, args) {
  if (args.length !== 1) {
    return [ERR_SYNTAX];
  }
  const id = parser.parseId(args[0]);
  if (id === null) {
    return [ERR_ARG];
  }
  if (!storeLib.hasItem(store, id)) {
    return [ERR_MISS];
  }
  const removed = storeLib.removeItem(store, id);
  storeLib.pushHistory(store, {
    op: "DEL", id: id, prev: storeLib.cloneItem(removed), next: null
  });
  return ["OK DEL " + id];
}

module.exports = { addItem, setItem, delItem };

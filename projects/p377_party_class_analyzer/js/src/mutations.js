"use strict";

const { inRange, parseInteger, validRole, validToken } = require("./parser");
const { MAX_CLASSES, ClassItem } = require("./store");

function addClass(store, args) {
  if (args.length !== 7) {
    return "ERR SYNTAX";
  }
  const cid = args[0];
  const name = args[1];
  if (!validToken(cid, 16) || !validToken(name, 24)) {
    return "ERR SYNTAX";
  }
  const role = validRole(args[2]);
  if (role === null) {
    return "ERR ROLE";
  }
  const values = [];
  for (const token of args.slice(3, 7)) {
    const number = parseInteger(token);
    if (number === null) {
      return "ERR ARG";
    }
    values.push(number);
  }
  const [atk, dfn, util, cost] = values;
  if (!inRange(atk, 0, 100) || !inRange(dfn, 0, 100)) {
    return "ERR RANGE";
  }
  if (!inRange(util, 0, 100) || !inRange(cost, 0, 1000)) {
    return "ERR RANGE";
  }
  if (store.classCount() >= MAX_CLASSES) {
    return "ERR FULL";
  }
  if (store.find(cid) !== null) {
    return "ERR DUP";
  }
  store.addClass(new ClassItem(cid, name, role, atk, dfn, util, cost));
  return `OK ADD id=${cid}`;
}

function updateClass(store, history, args) {
  if (args.length !== 5) {
    return "ERR SYNTAX";
  }
  const cid = args[0];
  if (!validToken(cid, 16)) {
    return "ERR SYNTAX";
  }
  const item = store.find(cid);
  if (item === null) {
    return "ERR MISSING";
  }
  const values = [];
  for (const token of args.slice(1, 5)) {
    const number = parseInteger(token);
    if (number === null) {
      return "ERR ARG";
    }
    values.push(number);
  }
  const [atk, dfn, util, cost] = values;
  if (!inRange(atk, 0, 100) || !inRange(dfn, 0, 100)) {
    return "ERR RANGE";
  }
  if (!inRange(util, 0, 100) || !inRange(cost, 0, 1000)) {
    return "ERR RANGE";
  }
  history.pushUpdate(cid, item);
  item.atk = atk;
  item.dfn = dfn;
  item.util = util;
  item.cost = cost;
  return `OK UPDATE id=${cid}`;
}

function pick(store, history, args) {
  if (args.length !== 1) {
    return "ERR SYNTAX";
  }
  const cid = args[0];
  if (!validToken(cid, 16)) {
    return "ERR SYNTAX";
  }
  if (store.find(cid) === null) {
    return "ERR MISSING";
  }
  if (store.partyIndex(cid) >= 0) {
    return "ERR DUP";
  }
  if (store.partySize() >= store.cap) {
    return "ERR FULL";
  }
  store.party.push(cid);
  history.pushPick(cid);
  return `OK PICK id=${cid} size=${store.partySize()}`;
}

function drop(store, history, args) {
  if (args.length !== 1) {
    return "ERR SYNTAX";
  }
  const cid = args[0];
  if (!validToken(cid, 16)) {
    return "ERR SYNTAX";
  }
  const index = store.partyIndex(cid);
  if (index < 0) {
    return "ERR MISSING";
  }
  store.party.splice(index, 1);
  history.pushDrop(cid, index);
  return `OK DROP id=${cid} size=${store.partySize()}`;
}

module.exports = { addClass, updateClass, pick, drop };

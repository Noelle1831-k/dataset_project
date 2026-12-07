"use strict";

const { parseTags, parseIntStrict, validToken, withinRange } = require("./parser");
const {
  MAX_FILTERS, addFilter, findFilter, makeFilter, removeFilter,
} = require("./store");
const { historyPush } = require("./history");

function addCommand(store, history, args) {
  if (args.length !== 5 && args.length !== 6) {
    return "ERR ARGS";
  }
  const fid = parseIntStrict(args[0]);
  if (fid === null) {
    return "ERR NUM";
  }
  if (fid <= 0) {
    return "ERR RANGE";
  }
  const name = args[1];
  const category = args[2];
  if (!validToken(name, 32) || !validToken(category, 24)) {
    return "ERR TOKEN";
  }
  const parsed = parseTags(args[3]);
  if (parsed.error !== null) {
    return parsed.error;
  }
  const strength = parseIntStrict(args[4]);
  if (strength === null) {
    return "ERR NUM";
  }
  if (!withinRange(strength, 0, 100)) {
    return "ERR RANGE";
  }
  let favorite = 0;
  if (args.length === 6) {
    favorite = parseIntStrict(args[5]);
    if (favorite === null) {
      return "ERR NUM";
    }
    if (favorite !== 0 && favorite !== 1) {
      return "ERR RANGE";
    }
  }
  if (findFilter(store, fid) !== null) {
    return "ERR DUP_ID";
  }
  if (store.length >= MAX_FILTERS) {
    return "ERR CAPACITY";
  }
  historyPush(history, store);
  addFilter(store, makeFilter(fid, name, category, parsed.tags, strength, favorite));
  return "OK ADD " + fid;
}

function updateCommand(store, history, args) {
  if (args.length !== 3) {
    return "ERR ARGS";
  }
  const fid = parseIntStrict(args[0]);
  if (fid === null) {
    return "ERR NUM";
  }
  if (fid <= 0) {
    return "ERR RANGE";
  }
  const item = findFilter(store, fid);
  if (item === null) {
    return "ERR NOT_FOUND";
  }
  const field = args[1];
  const valueText = args[2];
  let newValue;
  if (field === "name" || field === "category") {
    const limit = field === "name" ? 32 : 24;
    if (!validToken(valueText, limit)) {
      return "ERR TOKEN";
    }
    newValue = valueText;
  } else if (field === "tags") {
    const parsed = parseTags(valueText);
    if (parsed.error !== null) {
      return parsed.error;
    }
    newValue = parsed.tags;
  } else if (field === "strength") {
    newValue = parseIntStrict(valueText);
    if (newValue === null) {
      return "ERR NUM";
    }
    if (!withinRange(newValue, 0, 100)) {
      return "ERR RANGE";
    }
  } else if (field === "favorite") {
    newValue = parseIntStrict(valueText);
    if (newValue === null) {
      return "ERR NUM";
    }
    if (newValue !== 0 && newValue !== 1) {
      return "ERR RANGE";
    }
  } else {
    return "ERR FIELD";
  }
  historyPush(history, store);
  item[field] = newValue;
  return "OK UPDATE " + fid + " " + field;
}

function deleteCommand(store, history, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const fid = parseIntStrict(args[0]);
  if (fid === null) {
    return "ERR NUM";
  }
  if (fid <= 0) {
    return "ERR RANGE";
  }
  if (findFilter(store, fid) === null) {
    return "ERR NOT_FOUND";
  }
  historyPush(history, store);
  removeFilter(store, fid);
  return "OK DELETE " + fid;
}

function batchCommand(store, history, args) {
  if (args.length !== 2) {
    return "ERR ARGS";
  }
  const category = args[0];
  if (category !== "*" && !validToken(category, 24)) {
    return "ERR TOKEN";
  }
  const delta = parseIntStrict(args[1]);
  if (delta === null) {
    return "ERR NUM";
  }
  if (!withinRange(delta, -100, 100)) {
    return "ERR RANGE";
  }
  let affected = 0;
  for (let idx = 0; idx < store.length; idx += 1) {
    if (category === "*" || store[idx].category === category) {
      affected += 1;
    }
  }
  if (affected === 0) {
    return "OK BATCH 0";
  }
  historyPush(history, store);
  for (let idx = 0; idx < store.length; idx += 1) {
    const item = store[idx];
    if (category !== "*" && item.category !== category) {
      continue;
    }
    const value = item.strength + delta;
    item.strength = Math.max(0, Math.min(100, value));
  }
  return "OK BATCH " + affected;
}

module.exports = {
  addCommand,
  updateCommand,
  deleteCommand,
  batchCommand,
};

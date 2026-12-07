"use strict";

const ITEMS = ["HEAL", "BLADE", "WARD"];
const MAX_CHAMBERS = 64;
const MAX_HEROES = 8;
const MAX_HISTORY = 64;
const INT_CAP = 1000000000;

function splitTokens(line) {
  const parts = line.split(/\s+/);
  const tokens = [];
  for (let i = 0; i < parts.length; i++) {
    if (parts[i] !== "") {
      tokens.push(parts[i]);
    }
  }
  return tokens;
}

function parseInteger(text) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  let sign = 1;
  let body = text;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  } else if (body[0] === "+") {
    body = body.slice(1);
  }
  if (body === "") {
    return null;
  }
  let value = 0;
  for (let i = 0; i < body.length; i++) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > INT_CAP) {
      return null;
    }
  }
  return sign * value;
}

function parseCommand(tokens) {
  if (tokens.length === 0) {
    return null;
  }
  const name = tokens[0].toUpperCase();
  if (name === "") {
    return null;
  }
  return { name: name, args: tokens.slice(1) };
}

function arityOk(args, expected) {
  if (args.length !== expected) {
    return false;
  }
  for (let i = 0; i < args.length; i++) {
    if (args[i] === "") {
      return false;
    }
  }
  return true;
}

function intArg(args, index) {
  if (index < 0 || index >= args.length) {
    return null;
  }
  return parseInteger(args[index]);
}

function itemIndex(text) {
  const upper = text.toUpperCase();
  for (let i = 0; i < ITEMS.length; i++) {
    if (ITEMS[i] === upper) {
      return i;
    }
  }
  return null;
}

function itemName(index) {
  if (index < 0 || index >= ITEMS.length) {
    return "NONE";
  }
  return ITEMS[index];
}

module.exports = {
  ITEMS,
  MAX_CHAMBERS,
  MAX_HEROES,
  MAX_HISTORY,
  INT_CAP,
  splitTokens,
  parseInteger,
  parseCommand,
  arityOk,
  intArg,
  itemIndex,
  itemName,
};

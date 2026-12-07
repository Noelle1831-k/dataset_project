"use strict";

const { CLASSES } = require("./parser");

function matchesClass(ch, cls) {
  if (CLASSES.indexOf(cls) < 0) {
    return false;
  }
  return ch.cls === cls;
}

function byClass(roster, cls) {
  const matches = [];
  for (let i = 0; i < roster.length; i += 1) {
    if (matchesClass(roster[i], cls)) {
      matches.push(roster[i]);
    }
  }
  matches.sort((a, b) => {
    if (b.power !== a.power) {
      return b.power - a.power;
    }
    return a.id - b.id;
  });
  return matches;
}

function partyIds(store) {
  const ids = store.party.slice().sort((a, b) => a - b);
  const result = [];
  for (let i = 0; i < ids.length; i += 1) {
    if (store.get(ids[i]) !== undefined) {
      result.push(ids[i]);
    }
  }
  return result;
}

function queryKind(tokens) {
  if (tokens.length === 3 && tokens[1] === "CLASS") {
    if (CLASSES.indexOf(tokens[2]) >= 0) {
      return { mode: "class", cls: tokens[2] };
    }
    return null;
  }
  if (tokens.length === 2 && tokens[1] === "PARTY") {
    return { mode: "party", cls: null };
  }
  return null;
}

module.exports = { matchesClass, byClass, partyIds, queryKind };

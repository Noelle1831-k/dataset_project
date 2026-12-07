"use strict";

const parser = require("./parser");
const store = require("./store");
const hist = require("./history");

function doQuery(tokens, state, history) {
  if (tokens.length < 2) {
    return ["ERR SYNTAX"];
  }
  const sub = parser.normalizeName(tokens[1]);
  if (sub === "CASH") {
    if (tokens.length !== 2) {
      return ["ERR SYNTAX"];
    }
    if (!state.initialized) {
      return ["ERR NO_INIT"];
    }
    return ["CASH " + state.cash];
  }
  if (sub === "STATE") {
    if (tokens.length !== 2) {
      return ["ERR SYNTAX"];
    }
    if (!state.initialized) {
      return ["ERR NO_INIT"];
    }
    return ["STATE " + state.cash + " " + state.ticks + " " + state.priceBp + " ACTIVE"];
  }
  if (sub === "DEPT") {
    if (tokens.length !== 3) {
      return ["ERR SYNTAX"];
    }
    const dept = parser.normalizeName(tokens[2]);
    if (!store.validDept(dept)) {
      return ["ERR ARG"];
    }
    if (!state.initialized) {
      return ["ERR NO_INIT"];
    }
    return ["DEPT " + dept + " " + state.levels[dept] + " " + state.deptInvest[dept]];
  }
  if (sub === "HISTORY") {
    if (tokens.length !== 2) {
      return ["ERR SYNTAX"];
    }
    if (!state.initialized) {
      return ["ERR NO_INIT"];
    }
    return ["HISTORY " + hist.depth(history) + " " + hist.lastLabel(history)];
  }
  if (sub === "NET") {
    if (tokens.length !== 2) {
      return ["ERR SYNTAX"];
    }
    if (!state.initialized) {
      return ["ERR NO_INIT"];
    }
    const net = state.totalRev - state.totalOpex;
    return ["NET " + state.totalRev + " " + state.totalOpex + " " + net];
  }
  return ["ERR ARG"];
}

module.exports = { doQuery };

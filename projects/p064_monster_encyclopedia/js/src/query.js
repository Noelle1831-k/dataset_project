"use strict";

const P = require("./parser");
const R = require("./ranking");
const S = require("./store");

function detail(state, args) {
  if (args.length !== 1) {
    return { code: "ERR", payload: "ARG" };
  }
  const mid = P.parseUint(args[0]);
  if (mid === null) {
    return { code: "ERR", payload: "ARG" };
  }
  if (mid < 1 || mid > 9999) {
    return { code: "ERR", payload: "DOMAIN" };
  }
  const mon = S.find(state, mid);
  if (mon === null) {
    return { code: "ERR", payload: "NOENT" };
  }
  const flag = mon.defeated ? 1 : 0;
  const text = "MONSTER " + mon.mid + " " + mon.name + " " + mon.family + " " +
    mon.tier + " " + mon.hp + " " + mon.atk + " " + mon.dfn + " " +
    mon.reward + " " + mon.weakness + " " + flag + " " + S.threatScore(mon);
  return { code: "OK", payload: text };
}

function matches(mon, family, low, high) {
  if (family !== "*" && mon.family !== family) {
    return false;
  }
  if (mon.tier < low || mon.tier > high) {
    return false;
  }
  return true;
}

function collect(state, family, low, high) {
  const rows = [];
  for (let index = 0; index < state.items.length; index += 1) {
    const mon = state.items[index];
    if (matches(mon, family, low, high)) {
      rows.push(mon);
    }
  }
  return rows;
}

function search(state, args) {
  if (args.length !== 5) {
    return { code: "ERR", payload: "ARG" };
  }
  const family = args[0];
  if (family !== "*" && !P.isWord(family, P.FAMILY_MAX)) {
    return { code: "ERR", payload: "ARG" };
  }
  const low = P.parseUint(args[1]);
  const high = P.parseUint(args[2]);
  if (low === null || high === null) {
    return { code: "ERR", payload: "ARG" };
  }
  if (low < 1 || low > 10 || high < 1 || high > 10) {
    return { code: "ERR", payload: "DOMAIN" };
  }
  if (low > high) {
    return { code: "ERR", payload: "DOMAIN" };
  }
  const mode = args[3];
  if (!P.isSortMode(mode)) {
    return { code: "ERR", payload: "ARG" };
  }
  const limit = P.parseUint(args[4]);
  if (limit === null) {
    return { code: "ERR", payload: "ARG" };
  }
  if (limit < 0 || limit > S.CAPACITY) {
    return { code: "ERR", payload: "DOMAIN" };
  }
  const rows = collect(state, family, low, high);
  const matched = rows.length;
  const ordered = R.top(rows, mode, limit);
  const lines = ["SEARCH " + matched + " " + ordered.length];
  for (let index = 0; index < ordered.length; index += 1) {
    const mon = ordered[index];
    lines.push("ROW " + mon.mid + " " + mon.name + " " + mon.family + " " +
      mon.tier + " " + mon.reward + " " + S.threatScore(mon));
  }
  return { code: "OK", payload: lines.join("\n") };
}

module.exports = {
  detail: detail,
  matches: matches,
  collect: collect,
  search: search,
};

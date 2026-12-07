"use strict";
const lexer = require("./lexer");

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  return left > right ? 1 : 0;
}

function createSearch(registry) {
  function select(args) {
    const allowed = ["army", "realm", "terrain", "status", "min_troops", "sort", "limit"];
    if (!lexer.accepts(args, allowed, [])) {
      return "ERR BAD_ARGS";
    }
    const has = (key) => Object.prototype.hasOwnProperty.call(args, key);
    const ident = has("army") ? lexer.parseName(args.army) : null;
    const realm = has("realm") ? lexer.parseName(args.realm) : null;
    const terrain = has("terrain") ? lexer.parseTerrain(args.terrain) : null;
    const status = has("status") ? lexer.parseStatus(args.status) : null;
    const minimum = has("min_troops") ? lexer.parseIntToken(args.min_troops) : 0;
    const sortKey = has("sort") ? lexer.parseSort(args.sort) : "id";
    const limit = has("limit") ? lexer.parseIntToken(args.limit) : 10;
    if (has("army") && ident === null) {
      return "ERR BAD_ARGS";
    }
    if (has("realm") && realm === null) {
      return "ERR BAD_ARGS";
    }
    if (has("terrain") && terrain === null) {
      return "ERR BAD_ARGS";
    }
    if (has("status") && status === null) {
      return "ERR BAD_ARGS";
    }
    if (minimum === null || sortKey === null || limit === null || limit < 1 || limit > 100) {
      return "ERR BAD_ARGS";
    }
    const matches = [];
    for (const army of registry.armies) {
      if (ident !== null && army.ident !== ident) {
        continue;
      }
      if (realm !== null && army.realm !== realm) {
        continue;
      }
      if (terrain !== null && army.terrain !== terrain) {
        continue;
      }
      if (status !== null && army.status !== status) {
        continue;
      }
      if (army.troops < minimum) {
        continue;
      }
      matches.push(army);
    }
    matches.sort((left, right) => {
      if (sortKey === "troops") {
        return (right.troops - left.troops) || compareText(left.ident, right.ident);
      }
      if (sortKey === "terrain") {
        return compareText(left.terrain, right.terrain) || compareText(left.ident, right.ident);
      }
      if (sortKey === "realm") {
        return compareText(left.realm, right.realm) || compareText(left.ident, right.ident);
      }
      return compareText(left.ident, right.ident);
    });
    const rows = matches.slice(0, limit).map((army) =>
      `${army.ident}:${army.realm}:${army.troops}:${army.terrain}:${army.status}`);
    return `OK FILTER count=${matches.length} rows=${rows.length === 0 ? "-" : rows.join(";")}`;
  }

  return { select };
}

module.exports = { createSearch, compareText };

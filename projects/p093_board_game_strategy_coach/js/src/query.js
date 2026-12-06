"use strict";

const { arity, parseIntStrict } = require("./parser");
const { FIELDS, scoreOf } = require("./store");

const FIELD_NAMES = FIELDS.concat(["score"]);
const OPS = ["<", "<=", ">", ">=", "==", "!="];

function numericKey(player) {
  return Number.parseInt(player.pid.slice(1), 10);
}

function compare(left, op, right) {
  if (op === "<") {
    return left < right;
  }
  if (op === "<=") {
    return left <= right;
  }
  if (op === ">") {
    return left > right;
  }
  if (op === ">=") {
    return left >= right;
  }
  if (op === "==") {
    return left === right;
  }
  if (op === "!=") {
    return left !== right;
  }
  return false;
}

function select(game, field, op, value) {
  const picked = [];
  for (const player of game.players) {
    const left = player.getField(field);
    if (left === null) {
      continue;
    }
    if (compare(left, op, value)) {
      picked.push([numericKey(player), player.pid, left]);
    }
  }
  picked.sort((a, b) => a[0] - b[0]);
  const hits = [];
  for (const row of picked) {
    hits.push([row[1], row[2]]);
  }
  return hits;
}

function cmdQuery(game, tokens) {
  if (!game.ready) {
    return ["ERR NO_INIT"];
  }
  if (!arity(tokens, 4)) {
    return ["ERR ARGS"];
  }
  const field = tokens[1].toLowerCase();
  const op = tokens[2];
  const value = parseIntStrict(tokens[3], 0, 10000);
  if (!FIELD_NAMES.includes(field)) {
    return ["ERR BAD_FIELD"];
  }
  if (!OPS.includes(op)) {
    return ["ERR BAD_OP"];
  }
  if (value === null) {
    return ["ERR RANGE"];
  }
  const hits = select(game, field, op, value);
  const lines = ["QUERY " + String(hits.length)];
  for (const row of hits) {
    lines.push("Q " + row[0] + " " + String(row[1]));
  }
  return lines;
}

function topByScore(game, limit) {
  const ordered = game.players
    .slice()
    .sort((a, b) => {
      if (scoreOf(b) !== scoreOf(a)) {
        return scoreOf(b) - scoreOf(a);
      }
      if (b.vp !== a.vp) {
        return b.vp - a.vp;
      }
      return numericKey(a) - numericKey(b);
    });
  return ordered.slice(0, limit);
}

module.exports = { FIELD_NAMES, OPS, numericKey, compare, select, cmdQuery, topByScore };

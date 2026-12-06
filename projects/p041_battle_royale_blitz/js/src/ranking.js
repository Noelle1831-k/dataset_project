"use strict";

const query = require("./query");

const DEFAULT_LIMIT = 10;

function order(players) {
  const rows = players.slice();
  rows.sort(function (x, y) {
    if (x.kills !== y.kills) {
      return y.kills - x.kills;
    }
    if (x.hp !== y.hp) {
      return y.hp - x.hp;
    }
    if (x.weapon !== y.weapon) {
      return y.weapon - x.weapon;
    }
    if (x.id < y.id) {
      return -1;
    }
    if (x.id > y.id) {
      return 1;
    }
    return 0;
  });
  return rows;
}

function top(players, limit) {
  const rows = order(players);
  if (limit < 0) {
    limit = 0;
  }
  if (limit > rows.length) {
    limit = rows.length;
  }
  return rows.slice(0, limit);
}

function renderRow(pos, p) {
  return "RANK " + String(pos) + " " + p.id + " " + String(p.kills) + " " +
    String(p.hp) + " " + String(p.weapon) + " " + p.squad;
}

function doRank(a, args) {
  if (args.length > 1) {
    return ["ERR BAD_ARGS"];
  }
  let limit = DEFAULT_LIMIT;
  if (args.length === 1) {
    const tok = args[0];
    let body = tok;
    if (body.length > 0 && (body[0] === "-" || body[0] === "+")) {
      body = body.slice(1);
    }
    if (!body) {
      return ["ERR BAD_ARGS"];
    }
    for (const ch of body) {
      if (ch < "0" || ch > "9") {
        return ["ERR BAD_ARGS"];
      }
    }
    limit = Number(tok);
    if (!Number.isSafeInteger(limit) || limit < 0) {
      return ["ERR BAD_ARGS"];
    }
  }
  if (a === null || a === undefined) {
    return ["ERR NO_INIT"];
  }
  const rows = top(query.alive(a), limit);
  const lines = [];
  let pos = 1;
  for (const p of rows) {
    lines.push(renderRow(pos, p));
    pos += 1;
  }
  lines.push("OK RANK " + String(rows.length));
  return lines;
}

module.exports = { order, top, renderRow, doRank };

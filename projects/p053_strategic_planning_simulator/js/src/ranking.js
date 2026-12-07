"use strict";

const { parseInteger } = require("./parser");

function rankCompare(a, b) {
  if (a.power !== b.power) {
    return b.power - a.power;
  }
  if (a.cost !== b.cost) {
    return a.cost - b.cost;
  }
  if (a.uid < b.uid) {
    return -1;
  }
  if (a.uid > b.uid) {
    return 1;
  }
  return 0;
}

function buildRanking(units) {
  const rows = units.filter((unit) => unit.status === "ACTIVE");
  rows.sort(rankCompare);
  return rows;
}

function topK(units, k) {
  const rows = buildRanking(units);
  const limit = Math.min(k, rows.length);
  const out = [];
  let pos = 1;
  while (pos <= limit) {
    out.push({ pos, unit: rows[pos - 1] });
    pos += 1;
  }
  return out;
}

function bestPower(units) {
  let best = 0;
  let seen = false;
  for (const unit of units) {
    if (unit.status !== "ACTIVE") {
      continue;
    }
    if (!seen) {
      best = unit.power;
      seen = true;
    } else if (unit.power > best) {
      best = unit.power;
    }
  }
  return best;
}

function opTop(store, args) {
  if (args.length !== 1) {
    return ["ERR ARG"];
  }
  const k = parseInteger(args[0]);
  if (k === null) {
    return ["ERR ARG"];
  }
  if (k < 1 || k > 1000) {
    return ["ERR RANGE"];
  }
  const rows = [];
  for (const uid of store.ids()) {
    rows.push(store.units.get(uid));
  }
  const picked = topK(rows, k);
  if (picked.length === 0) {
    return ["EMPTY"];
  }
  return picked.map((entry) => "RANK " + entry.pos + " " + entry.unit.uid + " " + entry.unit.power);
}

module.exports = { rankCompare, buildRanking, topK, bestPower, opTop };

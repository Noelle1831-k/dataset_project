"use strict";

const { expectRange, parseLimit, parseRegion } = require("./parser");

function aggregate(store, region) {
  const totals = new Map();
  const ids = store.idsSorted();
  let i = 0;
  while (i < ids.length) {
    const rec = store.records.get(ids[i]);
    i += 1;
    if (region !== null && rec.region !== region) {
      continue;
    }
    const slot = totals.get(rec.rep);
    if (slot === undefined) {
      totals.set(rec.rep, { rep: rec.rep, total: rec.amount, units: rec.units, count: 1 });
    } else {
      slot.total += rec.amount;
      slot.units += rec.units;
      slot.count += 1;
    }
  }
  const rows = [];
  for (const slot of totals.values()) {
    rows.push(slot);
  }
  return rows;
}

function rankRows(rows) {
  rows.sort((left, right) => {
    if (left.total !== right.total) {
      return right.total - left.total;
    }
    if (left.units !== right.units) {
      return right.units - left.units;
    }
    if (left.rep < right.rep) {
      return -1;
    }
    if (left.rep > right.rep) {
      return 1;
    }
    return 0;
  });
  return rows;
}

function topK(rows, k) {
  const ordered = rankRows(rows);
  if (k >= ordered.length) {
    return ordered;
  }
  return ordered.slice(0, k);
}

function applyRank(store, tokens) {
  const n = expectRange(tokens, 2, 3);
  const k = parseLimit(tokens[1]);
  let region = null;
  if (n === 3) {
    region = parseRegion(tokens[2]);
  }
  const rows = topK(aggregate(store, region), k);
  const out = ["RANK " + String(rows.length)];
  let pos = 1;
  for (const row of rows) {
    out.push("POS " + String(pos) + " " + row.rep + " " + String(row.total) + " " + String(row.units));
    pos += 1;
  }
  return out;
}

module.exports = { aggregate, rankRows, topK, applyRank };

"use strict";

const parser = require("./parser");
const store = require("./store");
const query = require("./query");

function aggregate(ledger, month) {
  const totals = new Map();
  for (const rec of store.listSales(ledger)) {
    if (month !== 0 && rec.month !== month) {
      continue;
    }
    let agg = totals.get(rec.rep);
    if (agg === undefined) {
      agg = { amount: 0, units: 0 };
      totals.set(rec.rep, agg);
    }
    agg.amount += rec.amount;
    agg.units += rec.units;
  }
  return totals;
}

function ratioBp(achieved, target) {
  if (target === null || target <= 0) {
    return 0;
  }
  return Math.floor((achieved * 10000) / target);
}

function rankRows(ledger, totals, limit) {
  const reps = Array.from(totals.keys());
  reps.sort((a, b) => {
    const left = totals.get(a);
    const right = totals.get(b);
    if (left.amount !== right.amount) {
      return right.amount - left.amount;
    }
    if (left.units !== right.units) {
      return right.units - left.units;
    }
    return query.compareText(a, b);
  });
  const rows = [];
  let pos = 1;
  for (const rep of reps) {
    if (rows.length >= limit) {
      break;
    }
    const agg = totals.get(rep);
    const bp = ratioBp(agg.amount, store.getGoal(ledger, rep));
    rows.push([pos, rep, agg.amount, agg.units, bp]);
    pos += 1;
  }
  return rows;
}

function formatRank(row) {
  const pos = row[0];
  const rep = row[1];
  const amount = row[2];
  const units = row[3];
  const bp = row[4];
  return ["RANK", pos, rep, amount, units, bp].join(" ");
}

function runRank(ledger, tokens) {
  if (parser.arity(tokens) !== 2) {
    return "ERR SYNTAX";
  }
  const monthCheck = parser.checkMonth(tokens[1], true);
  if (monthCheck[0] !== "OK") {
    return monthCheck[0];
  }
  const limitCheck = parser.checkAmount(tokens[2], 100);
  if (limitCheck[0] !== "OK") {
    return limitCheck[0];
  }
  const limit = limitCheck[1];
  if (limit < 1) {
    return "ERR RANGE";
  }
  const rows = rankRows(ledger, aggregate(ledger, monthCheck[1]), limit);
  if (rows.length === 0) {
    return "NONE";
  }
  return rows.map(formatRank).join("\n");
}

module.exports = { aggregate, ratioBp, rankRows, formatRank, runRank };

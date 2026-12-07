"use strict";

const parser = require("./parser");
const store = require("./store");

function compareText(left, right) {
  if (left === right) {
    return 0;
  }
  return left < right ? -1 : 1;
}

function matches(rec, rep, month, region) {
  if (rep !== "ALL" && rec.rep !== rep) {
    return false;
  }
  if (month !== 0 && rec.month !== month) {
    return false;
  }
  if (region !== "ALL" && rec.region !== region) {
    return false;
  }
  return true;
}

function selectRows(ledger, rep, month, region) {
  const rows = [];
  for (const rec of store.listSales(ledger)) {
    if (matches(rec, rep, month, region)) {
      rows.push(rec);
    }
  }
  rows.sort((a, b) => {
    if (a.amount !== b.amount) {
      return b.amount - a.amount;
    }
    return compareText(a.id, b.id);
  });
  return rows;
}

function formatRow(rec) {
  return ["SALE", rec.id, rec.rep, rec.region, rec.amount, rec.units, rec.month].join(" ");
}

function runQuery(ledger, tokens) {
  if (parser.arity(tokens) !== 3) {
    return "ERR SYNTAX";
  }
  let rep = tokens[1];
  if (rep !== "ALL") {
    const repCheck = parser.checkIdent(rep);
    if (repCheck[0] !== "OK") {
      return repCheck[0];
    }
    rep = repCheck[1];
  }
  const monthCheck = parser.checkMonth(tokens[2], true);
  if (monthCheck[0] !== "OK") {
    return monthCheck[0];
  }
  let region = tokens[3];
  if (region !== "ALL") {
    const regionCheck = parser.checkIdent(region);
    if (regionCheck[0] !== "OK") {
      return regionCheck[0];
    }
    region = regionCheck[1];
  }
  const rows = selectRows(ledger, rep, monthCheck[1], region);
  if (rows.length === 0) {
    return "NONE";
  }
  return rows.map(formatRow).join("\n");
}

module.exports = { compareText, matches, selectRows, formatRow, runQuery };

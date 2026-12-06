"use strict";

const P = require("./parser");
const ranking = require("./ranking");

function aggregate(expenses, keyFn) {
  const totals = new Map();
  for (const entry of expenses) {
    const key = keyFn(entry);
    const prev = totals.has(key) ? totals.get(key) : 0;
    totals.set(key, prev + entry.cents);
  }
  return totals;
}

function pct(part, whole) {
  if (whole === 0) {
    return "0.00";
  }
  const scale = Math.abs(whole);
  const num = BigInt(Math.abs(part)) * 10000n;
  const twice = 2n * BigInt(scale);
  const q = (2n * num + BigInt(scale)) / twice;
  const units = q / 100n;
  const frac = (q % 100n).toString().padStart(2, "0");
  return units.toString() + "." + frac;
}

function fmt2(value) {
  let v = value;
  if (Math.abs(v) < 1e-9) {
    v = 0;
  }
  return v.toFixed(2);
}

function report(state) {
  const spans = aggregate(state.expenses(), (entry) => entry.cat);
  const keys = Array.from(spans.keys());
  keys.sort((a, b) => {
    if (spans.get(a) !== spans.get(b)) {
      return spans.get(b) - spans.get(a);
    }
    return a < b ? -1 : a > b ? 1 : 0;
  });
  const out = [];
  for (const cat of keys) {
    const spent = spans.get(cat);
    const goal = state.goals.has(cat) ? state.goals.get(cat) : 0;
    let ratio = "-";
    let status = "NONE";
    if (goal > 0) {
      ratio = pct(spent, goal);
      if (spent > goal) {
        status = "OVER";
      } else if (spent === goal) {
        status = "MET";
      } else {
        status = "UNDER";
      }
    }
    out.push("R " + cat + " " + spent + " " + goal + " " + ratio + " " + status);
  }
  const inc = state.incomeTotal();
  const spent = state.expenseTotal();
  const bal = inc - spent;
  out.push("BAL " + inc + " " + spent + " " + bal + " " + pct(bal, inc));
  return out.join("\n");
}

function suggest(state, toks) {
  const n = P.toCents(toks[1]);
  if (n === null) {
    return P.ERR_SYNTAX;
  }
  if (n <= 0) {
    return P.ERR_DOMAIN;
  }
  const spans = aggregate(state.expenses(), (entry) => entry.cat);
  let total = 0;
  for (const spent of spans.values()) {
    total += spent;
  }
  const items = ranking.topCategories(spans, n);
  const out = ["SUG " + items.length];
  for (const pair of items) {
    out.push(pair[0] + " " + pair[1] + " " + pct(pair[1], total));
  }
  return out.join("\n");
}

function stats(state) {
  const allrows = Array.from(state.entries.values());
  let total = 0;
  let minimum = 0;
  let maximum = 0;
  if (allrows.length > 0) {
    minimum = allrows[0].cents;
    maximum = allrows[0].cents;
    for (const entry of allrows) {
      if (entry.cents < minimum) {
        minimum = entry.cents;
      }
      if (entry.cents > maximum) {
        maximum = entry.cents;
      }
      total += entry.cents;
    }
  }
  const avg = allrows.length === 0 ? 0 : total / allrows.length;
  const cats = new Set(state.expenses().map((entry) => entry.cat)).size;
  return "STATS inc=" + state.incomes().length +
    " exp=" + state.expenses().length +
    " cats=" + cats +
    " goals=" + state.goals.size +
    " ledger=" + state.ledger.length +
    " max=" + maximum +
    " min=" + minimum +
    " avg=" + fmt2(avg);
}

module.exports = { aggregate, pct, fmt2, report, suggest, stats };

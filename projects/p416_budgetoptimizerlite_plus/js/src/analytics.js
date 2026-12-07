"use strict";

const ranking = require("./ranking");

function totals(store) {
  let income = 0;
  let expense = 0;
  let rows = 0;
  const amounts = [];
  for (const ent of store.items.values()) {
    rows += 1;
    if (ent.kind === "inc") {
      income += ent.amount;
    } else {
      expense += ent.amount;
      amounts.push(ent.amount);
    }
  }
  return { income: income, expense: expense, rows: rows, amounts: amounts };
}

function lowerMedian(amounts) {
  if (amounts.length === 0) {
    return 0;
  }
  const ordered = amounts.slice().sort((a, b) => a - b);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function overspent(store) {
  const spend = ranking.collectSpend(store);
  let count = 0;
  for (const cat of spend.keys()) {
    const limit = store.limitOf(cat);
    if (limit > 0 && spend.get(cat) > limit) {
      count += 1;
    }
  }
  return count;
}

function extrema(amounts) {
  if (amounts.length === 0) {
    return { max: 0, min: 0 };
  }
  let max = amounts[0];
  let min = amounts[0];
  for (const value of amounts) {
    if (value > max) {
      max = value;
    }
    if (value < min) {
      min = value;
    }
  }
  return { max: max, min: min };
}

function reportLines(store) {
  const agg = totals(store);
  const spend = ranking.collectSpend(store);
  const avg = agg.amounts.length === 0 ? 0 : Math.floor(agg.expense / agg.amounts.length);
  const edges = extrema(agg.amounts);
  const lines = [];
  lines.push("INC " + agg.income);
  lines.push("EXP " + agg.expense);
  lines.push("NET " + (agg.income - agg.expense));
  lines.push("CNT " + agg.rows);
  lines.push("AVG " + avg);
  lines.push("MED " + lowerMedian(agg.amounts));
  lines.push("MAX " + edges.max);
  lines.push("MIN " + edges.min);
  lines.push("CATS " + spend.size);
  lines.push("OVER " + overspent(store));
  return lines;
}

module.exports = { totals, lowerMedian, overspent, extrema, reportLines };

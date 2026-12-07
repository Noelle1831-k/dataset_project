"use strict";

const query = require("./query");

function totals(st) {
  let income = 0;
  for (const e of st.incomes()) {
    income += e.amount;
  }
  let expense = 0;
  for (const e of st.expenses()) {
    expense += e.amount;
  }
  return [income, expense];
}

function goalBlock(st) {
  const hits = query.overGoal(st);
  let goalSum = 0;
  let covered = 0;
  for (const e of st.expenses()) {
    goalSum += e.goal;
    if (e.goal <= 0) {
      continue;
    }
    const ratioBp = Math.floor((e.amount * 10000) / e.goal);
    if (ratioBp >= 10000) {
      covered += e.amount;
    }
  }
  return [hits.length, goalSum, covered];
}

function averages(st) {
  const exps = st.expenses();
  const incs = st.incomes();
  let expTotal = 0;
  for (const e of exps) {
    expTotal += e.amount;
  }
  let incTotal = 0;
  for (const e of incs) {
    incTotal += e.amount;
  }
  const avgExp = exps.length > 0 ? Math.floor(expTotal / exps.length) : 0;
  const avgInc = incs.length > 0 ? Math.floor(incTotal / incs.length) : 0;
  return [avgExp, avgInc];
}

function lowerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const idx = Math.floor((ordered.length - 1) / 2);
  return ordered[idx];
}

function medians(st) {
  const expAmounts = [];
  for (const e of st.expenses()) {
    expAmounts.push(e.amount);
  }
  const incAmounts = [];
  for (const e of st.incomes()) {
    incAmounts.push(e.amount);
  }
  return [lowerMedian(expAmounts), lowerMedian(incAmounts)];
}

function topCategory(st) {
  const buckets = {};
  const order = [];
  let expTotal = 0;
  for (const e of st.expenses()) {
    expTotal += e.amount;
    if (!Object.prototype.hasOwnProperty.call(buckets, e.cat)) {
      buckets[e.cat] = 0;
      order.push(e.cat);
    }
    buckets[e.cat] += e.amount;
  }
  if (order.length === 0) {
    return ["-", 0, 0];
  }
  let best = order[0];
  let bestTotal = buckets[best];
  for (const cat of order) {
    const total = buckets[cat];
    if (total > bestTotal) {
      best = cat;
      bestTotal = total;
    } else if (total === bestTotal && cat < best) {
      best = cat;
      bestTotal = total;
    }
  }
  if (expTotal === 0) {
    return [best, bestTotal, 0];
  }
  const share = Math.floor((bestTotal * 10000) / expTotal);
  return [best, bestTotal, share];
}

function stats(st, tokens) {
  if (tokens.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const [income, expense] = totals(st);
  const net = income - expense;
  const balance = net > 0 ? net : 0;
  const [count, goalSum, covered] = goalBlock(st);
  const [avgExp, avgInc] = averages(st);
  const [medExp, medInc] = medians(st);
  const [cat, catTotal, share] = topCategory(st);
  return [
    "BAL " + income + " " + expense + " " + net + " " + balance,
    "GOALS " + count + " " + goalSum + " " + covered,
    "AVG " + avgExp + " " + avgInc,
    "MED " + medExp + " " + medInc,
    "TOP " + cat + " " + catTotal + " " + share,
  ];
}

module.exports = { totals, goalBlock, averages, lowerMedian, medians, topCategory, stats };

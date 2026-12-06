"use strict";

function computeStats(state) {
  const amounts = [];
  let total = 0;
  for (const expense of state.expenses.values()) {
    amounts.push(expense.amount);
    total += expense.amount;
  }
  const count = amounts.length;
  if (count === 0) {
    return [0, 0, 0, 0, 0, 0];
  }
  amounts.sort((a, b) => a - b);
  const average = Math.floor(total / count);
  let middle;
  if (count % 2 === 0) {
    middle = Math.floor((amounts[count / 2 - 1] + amounts[count / 2]) / 2);
  } else {
    middle = amounts[(count - 1) / 2];
  }
  return [count, total, average, middle, amounts[count - 1], amounts[0]];
}

function reportStats(state) {
  const [count, total, average, middle, high, low] = computeStats(state);
  const lines = ["STATS " + count + " " + total + " " + average + " " + middle + " " + high + " " + low];
  lines.push("REMAIN " + state.balance + " " + state.remaining());
  let over = 0;
  for (const category of state.budgets.keys()) {
    if (state.categorySpend(category) > state.budgets.get(category)) {
      over += 1;
    }
  }
  lines.push("BUDGETS " + state.budgets.size + " " + over);
  return lines;
}

function goalPct(goal) {
  let pct = Math.floor((goal.saved * 10000) / goal.target);
  if (pct > 10000) {
    pct = 10000;
  }
  return pct;
}

function goalRows(state) {
  const rows = [];
  for (const goal of state.goals.values()) {
    rows.push(goal);
  }
  rows.sort((a, b) => {
    const left = BigInt(a.saved) * BigInt(a.target);
    const right = BigInt(b.saved) * BigInt(b.target);
    if (left > right) {
      return -1;
    }
    if (left < right) {
      return 1;
    }
    return a.gid - b.gid;
  });
  return rows;
}

function reportGoals(state) {
  const rows = goalRows(state);
  const lines = [];
  let savedSum = 0;
  let targetSum = 0;
  for (const goal of rows) {
    let monthsLeft;
    if (goal.saved >= goal.target) {
      monthsLeft = 0;
    } else {
      monthsLeft = Math.floor((goal.target - goal.saved + goal.monthly - 1) / goal.monthly);
    }
    lines.push("G " + goal.gid + " " + goal.saved + " " + goal.target + " " + goalPct(goal) + " " + monthsLeft);
    savedSum += goal.saved;
    targetSum += goal.target;
  }
  lines.push("SUM " + rows.length + " " + savedSum + " " + targetSum);
  return lines;
}

function recommendationRows(state) {
  const rows = [];
  for (const category of state.budgets.keys()) {
    const limit = state.budgets.get(category);
    const spend = state.categorySpend(category);
    if (spend > limit) {
      rows.push([category, spend - limit, limit]);
    }
  }
  rows.sort((a, b) => b[1] - a[1] || (a[0] < b[0] ? -1 : a[0] > b[0] ? 1 : 0));
  return rows;
}

function reportRec(state) {
  const rows = recommendationRows(state);
  const lines = [];
  let potential = 0;
  let shown = 0;
  for (const row of rows) {
    potential += row[1];
    if (shown < 3) {
      lines.push("REC " + (shown + 1) + " " + row[0] + " " + row[1] + " " + row[2]);
      shown += 1;
    }
  }
  lines.push("POTENTIAL " + potential);
  return lines;
}

module.exports = { computeStats, reportStats, goalPct, goalRows, reportGoals, recommendationRows, reportRec };

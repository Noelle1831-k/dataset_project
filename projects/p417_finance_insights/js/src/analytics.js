function computeMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = [];
  for (const value of values) {
    ordered.push(value);
  }
  ordered.sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function summarize(store) {
  let income = 0;
  let expense = 0;
  let count = 0;
  const expenseValues = [];
  for (const item of store.items.values()) {
    count += 1;
    if (item.type === "I") {
      income += item.amount;
    } else {
      expense += item.amount;
      expenseValues.push(item.amount);
    }
  }
  let average = 0;
  if (expenseValues.length > 0) {
    average = Math.floor(expense / expenseValues.length);
  }
  return {
    income,
    expense,
    net: income - expense,
    count,
    avg_expense: average,
    median_expense: computeMedian(expenseValues),
  };
}

function formatSummary(summary) {
  return [
    "STATS income=" + summary.income,
    "expense=" + summary.expense,
    "net=" + summary.net,
    "count=" + summary.count,
    "avg_expense=" + summary.avg_expense,
    "median_expense=" + summary.median_expense,
  ].join(" ");
}

function categoryExtremes(store) {
  const table = new Map();
  for (const item of store.items.values()) {
    let pair = table.get(item.category);
    if (pair === undefined) {
      pair = [0, 0];
      table.set(item.category, pair);
    }
    if (item.type === "I") {
      pair[0] += item.amount;
    } else {
      pair[1] += item.amount;
    }
  }
  let highest = 0;
  let lowest = 0;
  for (const pair of table.values()) {
    const net = pair[0] - pair[1];
    highest = Math.max(highest, net);
    lowest = Math.min(lowest, net);
  }
  return [highest, lowest];
}

module.exports = {
  computeMedian,
  summarize,
  formatSummary,
  categoryExtremes,
};

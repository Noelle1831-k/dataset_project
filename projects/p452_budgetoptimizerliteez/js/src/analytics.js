"use strict";

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const mid = Math.floor((ordered.length - 1) / 2);
  return ordered[mid];
}

function handleStats(store) {
  let income = 0;
  let expense = 0;
  let incomeCount = 0;
  let expenseCount = 0;
  for (const entry of store.items) {
    if (entry.kind === "I") {
      income += entry.cents;
      incomeCount += 1;
    } else {
      expense += entry.cents;
      expenseCount += 1;
    }
  }
  const amounts = store.expenseAmounts();
  let mean = 0;
  if (expenseCount > 0) {
    mean = Math.floor(expense / expenseCount);
  }
  const totals = store.spendingByCategory();

  let topCat = "-";
  let topSpent = 0;
  for (const [cat, spent] of totals) {
    if (spent > topSpent || (spent === topSpent && (topCat === "-" || cat < topCat))) {
      topCat = cat;
      topSpent = spent;
    }
  }

  let over = 0;
  for (const cat of store.goals.keys()) {
    const spent = totals.has(cat) ? totals.get(cat) : 0;
    if (spent > store.goals.get(cat)) {
      over += 1;
    }
  }

  const lines = [
    "STATS income " + String(income),
    "STATS expense " + String(expense),
    "STATS net " + String(income - expense),
    "STATS counts " + String(incomeCount) + " " + String(expenseCount),
    "STATS mean " + String(mean),
    "STATS median " + String(medianOf(amounts)),
    "STATS goals " + String(store.goals.size) + " " + String(over),
    "STATS top " + topCat + " " + String(topSpent),
  ];

  const ranked = Array.from(totals.entries()).sort((a, b) => {
    if (b[1] !== a[1]) {
      return b[1] - a[1];
    }
    return a[0] < b[0] ? -1 : a[0] > b[0] ? 1 : 0;
  });
  for (const [cat, spent] of ranked) {
    const points = expense > 0 ? Math.floor((spent * 10000) / expense) : 0;
    lines.push("BREAK " + cat + " " + String(spent) + " " + String(points));
  }

  const goalCats = Array.from(store.goals.keys()).sort();
  for (const cat of goalCats) {
    const spent = totals.has(cat) ? totals.get(cat) : 0;
    if (spent > store.goals.get(cat)) {
      lines.push("ALERT " + cat + " " + String(spent) + " "
        + String(store.goals.get(cat)));
    }
  }
  return lines;
}

module.exports = { medianOf, handleStats };

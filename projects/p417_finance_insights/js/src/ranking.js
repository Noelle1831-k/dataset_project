function newStat(category) {
  return {
    category,
    income: 0,
    expense: 0,
    net: 0,
    count: 0,
  };
}

function buildCategories(store) {
  const table = new Map();
  for (const item of store.items.values()) {
    let row = table.get(item.category);
    if (row === undefined) {
      row = newStat(item.category);
      table.set(item.category, row);
    }
    if (item.type === "I") {
      row.income += item.amount;
    } else {
      row.expense += item.amount;
    }
    row.count += 1;
  }
  for (const row of table.values()) {
    row.net = row.income - row.expense;
  }
  return table;
}

function rankKey(left, right) {
  if (left.net !== right.net) {
    return right.net - left.net;
  }
  if (left.category < right.category) {
    return -1;
  }
  if (left.category > right.category) {
    return 1;
  }
  return 0;
}

function sortCategories(rows) {
  return rows.sort(rankKey);
}

function topCategories(store, limit) {
  const table = buildCategories(store);
  const rows = [];
  for (const row of table.values()) {
    rows.push(row);
  }
  sortCategories(rows);
  if (limit < rows.length) {
    return rows.slice(0, limit);
  }
  return rows;
}

function bestCategory(store) {
  const rows = topCategories(store, 1);
  if (rows.length === 0) {
    return null;
  }
  return rows[0];
}

module.exports = {
  newStat,
  buildCategories,
  sortCategories,
  topCategories,
  bestCategory,
};

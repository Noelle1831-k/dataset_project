"use strict";

const { validateFilter, validateTop } = require("./domain");

function compareValues(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function fieldValue(user, category, field) {
  if (field === "spent") return user.spends.get(category) || 0;
  if (field === "budget") return user.budgets.get(category) || 0;
  if (field === "id") return user.id;
  return user.name;
}

function filterUsers(registry, pairs) {
  const query = validateFilter(pairs);
  const rows = [];
  for (const user of registry.users.values()) {
    if (!user.budgets.has(query.category)) continue;
    const spent = user.spends.get(query.category) || 0;
    if (spent >= query.min && spent <= query.max) rows.push(user);
  }
  rows.sort((a, b) => compareValues(a.id, b.id));
  rows.sort((a, b) => {
    const diff = compareValues(fieldValue(a, query.category, query.sort),
      fieldValue(b, query.category, query.sort));
    return query.order === "desc" ? -diff : diff;
  });
  const lines = [`FILTER count=${rows.length} category=${query.category}`];
  for (const user of rows) {
    const spent = user.spends.get(query.category) || 0;
    const limit = user.budgets.get(query.category) || 0;
    lines.push(`ITEM id=${user.id} name=${user.name} spent=${spent} limit=${limit}`);
  }
  return lines;
}

function rankUsers(registry, pairs) {
  const query = validateTop(pairs);
  const rows = [];
  for (const user of registry.users.values()) {
    if (query.category !== null && !user.budgets.has(query.category)) continue;
    const score = query.category === null ? registry.totalSpent(user)
      : (user.spends.get(query.category) || 0);
    rows.push({ id: user.id, score });
  }
  rows.sort((a, b) => compareValues(a.id, b.id));
  rows.sort((a, b) => b.score - a.score);
  const chosen = rows.slice(0, query.n);
  const label = query.category === null ? "ALL" : query.category;
  const lines = [`TOP count=${chosen.length} requested=${query.n} category=${label}`];
  chosen.forEach((row, index) => {
    lines.push(`RANK pos=${index + 1} id=${row.id} spent=${row.score}`);
  });
  return lines;
}

module.exports = { compareValues, filterUsers, rankUsers };

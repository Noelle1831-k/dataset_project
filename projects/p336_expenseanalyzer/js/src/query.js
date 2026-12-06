"use strict";

function filterEntries(entries, category) {
  if (category === null || category === undefined) {
    return entries.slice();
  }
  const picked = [];
  for (let i = 0; i < entries.length; i += 1) {
    if (entries[i].category === category) {
      picked.push(entries[i]);
    }
  }
  return picked;
}

function listLines(entries, category) {
  const rows = filterEntries(entries, category);
  rows.sort((a, b) => a.eid - b.eid);
  const lines = [];
  let total = 0;
  for (let i = 0; i < rows.length; i += 1) {
    lines.push(rows[i].asLine());
    total += rows[i].amount;
  }
  lines.push("END " + rows.length + " " + total);
  return lines;
}

function idsAscending(entries) {
  const out = [];
  for (let i = 0; i < entries.length; i += 1) {
    out.push(entries[i].eid);
  }
  out.sort((a, b) => a - b);
  return out;
}

function categoryTotals(entries, kind) {
  const totals = {};
  for (let i = 0; i < entries.length; i += 1) {
    const item = entries[i];
    if (kind !== null && item.kind !== kind) {
      continue;
    }
    if (!(item.category in totals)) {
      totals[item.category] = 0;
    }
    totals[item.category] += item.amount;
  }
  return totals;
}

function findByCategory(entries, category) {
  return filterEntries(entries, category);
}

module.exports = { filterEntries, listLines, idsAscending, categoryTotals, findByCategory };

const { allRows } = require("./store");

function inWindow(entry, low, high) {
  return entry.day >= low && entry.day <= high;
}

function matchesKind(entry, kind) {
  return kind === null || entry.kind === kind;
}

function scan(store, low, high, kind) {
  const found = [];
  const rows = allRows(store);
  let index = 0;
  while (index < rows.length) {
    const entry = rows[index];
    index += 1;
    if (!inWindow(entry, low, high)) {
      continue;
    }
    if (!matchesKind(entry, kind)) {
      continue;
    }
    found.push(entry);
  }
  return found;
}

function listSchedule(store, low, high, kind) {
  const found = scan(store, low, high, kind);
  found.sort((left, right) => {
    if (left.day !== right.day) {
      return left.day - right.day;
    }
    return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
  });
  return found;
}

function collectCategory(store, low, high, category) {
  const found = [];
  for (const entry of allRows(store)) {
    if (entry.day < low || entry.day > high) {
      continue;
    }
    if (entry.category === category) {
      found.push(entry);
    }
  }
  return found;
}

module.exports = { inWindow, matchesKind, scan, listSchedule, collectCategory };

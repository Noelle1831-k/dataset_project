"use strict";

function compare(left, right) {
  if (left.size !== right.size) {
    return left.size > right.size ? -1 : 1;
  }
  if (left.name !== right.name) {
    return left.name < right.name ? -1 : 1;
  }
  if (left.eid !== right.eid) {
    return left.eid < right.eid ? -1 : 1;
  }
  return 0;
}

function sortEntries(rows) {
  return rows.slice().sort(compare);
}

function topEntries(store, k) {
  const rows = sortEntries(store.live());
  if (k >= rows.length) {
    return rows;
  }
  return rows.slice(0, k);
}

function topRows(store, k) {
  const picked = topEntries(store, k);
  const lines = ["OK " + picked.length];
  for (let index = 0; index < picked.length; index += 1) {
    const entry = picked[index];
    const rank = index + 1;
    lines.push(rank + " " + entry.eid + " " + entry.name + " " + entry.size + " " + entry.folder);
  }
  return lines;
}

module.exports = { compare, sortEntries, topEntries, topRows };

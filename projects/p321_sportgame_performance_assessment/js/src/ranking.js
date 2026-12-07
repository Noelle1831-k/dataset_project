"use strict";

const query = require("./query");

function sortRows(rows) {
  const ordered = rows.slice();
  ordered.sort((left, right) => {
    if (left.total !== right.total) {
      return right.total - left.total;
    }
    if (left.goals !== right.goals) {
      return right.goals - left.goals;
    }
    if (left.ath_id < right.ath_id) {
      return -1;
    }
    if (left.ath_id > right.ath_id) {
      return 1;
    }
    return 0;
  });
  return ordered;
}

function topRows(store, minTotal, limit) {
  const rows = query.candidates(store, minTotal);
  const ordered = sortRows(rows);
  if (ordered.length > limit) {
    return ordered.slice(0, limit);
  }
  return ordered;
}

function formatTop(rows) {
  const lines = ["TOP " + rows.length];
  let rank = 1;
  for (let idx = 0; idx < rows.length; idx += 1) {
    const row = rows[idx];
    lines.push(rank + " " + row.ath_id + " " + row.name + " " + row.total + " " + row.records);
    rank += 1;
  }
  return lines.join("\n");
}

module.exports = { sortRows, topRows, formatTop };

"use strict";

const domain = require("./domain");

function matches(row, status, minSkill) {
  if (status !== "ALL" && row.status !== status) {
    return false;
  }
  return row.skill >= minSkill;
}

function compareRows(left, right, sortKey) {
  if (sortKey === "skill") {
    if (left.skill !== right.skill) {
      return left.skill > right.skill ? -1 : 1;
    }
  } else if (sortKey === "score") {
    if (left.score !== right.score) {
      return left.score > right.score ? -1 : 1;
    }
  }
  if (left.oid === right.oid) {
    return 0;
  }
  return left.oid < right.oid ? -1 : 1;
}

function sortRows(rows, sortKey) {
  const ordered = rows.slice();
  let index = 1;
  while (index < ordered.length) {
    const probe = ordered[index];
    let cursor = index - 1;
    while (cursor >= 0) {
      if (compareRows(ordered[cursor], probe, sortKey) <= 0) {
        break;
      }
      ordered[cursor + 1] = ordered[cursor];
      cursor -= 1;
    }
    ordered[cursor + 1] = probe;
    index += 1;
  }
  return ordered;
}

function selectRows(registry, status, minSkill, sortKey, limit) {
  const picked = [];
  for (const row of registry.allRows()) {
    if (matches(row, status, minSkill)) {
      picked.push(row);
    }
  }
  let ordered = sortRows(picked, sortKey);
  if (limit !== null && limit < ordered.length) {
    ordered = ordered.slice(0, limit);
  }
  return ordered;
}

function statusIsValid(status) {
  if (status === "ALL") {
    return true;
  }
  return domain.VALID_STATUSES.indexOf(status) >= 0;
}

function lowerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function spreadOf(values) {
  if (values.length === 0) {
    return 0;
  }
  let low = values[0];
  let high = values[0];
  for (const value of values) {
    if (value < low) {
      low = value;
    }
    if (value > high) {
      high = value;
    }
  }
  return high - low;
}

module.exports = {
  matches,
  compareRows,
  sortRows,
  selectRows,
  statusIsValid,
  lowerMedian,
  spreadOf,
};

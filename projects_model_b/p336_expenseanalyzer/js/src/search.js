"use strict";

function compareNames(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function filterRecords(records, category, low, high) {
  const chosen = records.filter((item) => {
    if (category !== "*" && item.category !== category) {
      return false;
    }
    return item.amount >= low && item.amount <= high;
  });
  chosen.sort((left, right) => {
    if (left.amount !== right.amount) {
      return left.amount - right.amount;
    }
    return compareNames(left.recordId, right.recordId);
  });
  return chosen;
}

function rankCategories(cells, limit) {
  const rows = [];
  cells.forEach((cell, category) => {
    rows.push({ category, total: cell[0], records: cell[1] });
  });
  rows.sort((left, right) => {
    if (left.total !== right.total) {
      return right.total - left.total;
    }
    return compareNames(left.category, right.category);
  });
  return rows.slice(0, limit);
}

function collectAmounts(records) {
  return records.map((item) => item.amount);
}

function totalCount(rows) {
  return rows.length;
}

module.exports = { filterRecords, rankCategories, collectAmounts, totalCount, compareNames };

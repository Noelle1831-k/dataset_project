"use strict";

const { STATUS, statusFor } = require("./domain");

const SORT_KEYS = new Set(["amount_desc", "amount_asc", "security_desc", "id_asc"]);

function compareIds(left, right) {
  if (left.docId < right.docId) {
    return -1;
  }
  if (left.docId > right.docId) {
    return 1;
  }
  return 0;
}

function orderDocuments(records, mode) {
  const rows = records.slice();
  if (mode === "amount_desc") {
    rows.sort((left, right) => (right.amount - left.amount) || compareIds(left, right));
  } else if (mode === "amount_asc") {
    rows.sort((left, right) => (left.amount - right.amount) || compareIds(left, right));
  } else if (mode === "security_desc") {
    rows.sort((left, right) => (right.security - left.security) || compareIds(left, right));
  } else {
    rows.sort(compareIds);
  }
  return rows;
}

function filterRecords(records, category, minimum, maximum, security, mode, limit) {
  let selected = records.filter((doc) => {
    if (category !== "*" && doc.category !== category) {
      return false;
    }
    if (doc.amount < minimum || doc.amount > maximum) {
      return false;
    }
    return doc.security >= security;
  });
  selected = orderDocuments(selected, mode);
  return limit > 0 ? selected.slice(0, limit) : selected;
}

function categoryTotals(records, day) {
  const groups = new Map();
  records.forEach((doc) => {
    if (statusFor(doc, day) === STATUS.EXPIRED) {
      return;
    }
    const entry = groups.get(doc.category) || { count: 0, amount: 0 };
    entry.count += 1;
    entry.amount += doc.amount;
    groups.set(doc.category, entry);
  });
  const ranking = Array.from(groups.entries()).map(([name, entry]) => ({
    name, count: entry.count, amount: entry.amount,
  }));
  ranking.sort((left, right) => (right.amount - left.amount) ||
    (left.name < right.name ? -1 : (left.name > right.name ? 1 : 0)));
  return ranking;
}

function topCategories(records, day, topK) {
  return categoryTotals(records, day).slice(0, topK);
}

module.exports = { SORT_KEYS, compareIds, filterRecords, categoryTotals, topCategories };

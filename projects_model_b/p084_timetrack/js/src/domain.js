"use strict";

const MIN_MINUTES = 1;
const MAX_MINUTES = 1440;
const MAX_ACTIVE = 2000;
const MAX_PERIOD = 1000000;
const MAX_LIMIT = 10000;
const MAX_ROLLBACK = 1000;
const SORT_FIELDS = ["id", "minutes", "category"];

function buildActivity(ident, category, minutes) {
  return { ident, category, minutes };
}

function directionFor(order) {
  return order === "asc" ? 1 : -1;
}

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function canonicalRow(activity) {
  return `ROW ${activity.ident} ${activity.category} ${activity.minutes}`;
}

function categoryOrder(category) {
  return category;
}

module.exports = {
  MIN_MINUTES,
  MAX_MINUTES,
  MAX_ACTIVE,
  MAX_PERIOD,
  MAX_LIMIT,
  MAX_ROLLBACK,
  SORT_FIELDS,
  buildActivity,
  directionFor,
  compareText,
  canonicalRow,
  categoryOrder,
};

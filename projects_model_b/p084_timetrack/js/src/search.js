"use strict";

const { SORT_FIELDS, directionFor, compareText } = require("./domain");

function select(entries, category, low, high) {
  return entries.filter((activity) => {
    if (category !== undefined && activity.category !== category) {
      return false;
    }
    return activity.minutes >= low && activity.minutes <= high;
  });
}

function sortEntries(entries, field, order) {
  if (!SORT_FIELDS.includes(field)) {
    throw new Error("ERR ARG");
  }
  const direction = directionFor(order);
  const byIdent = entries.slice().sort((a, b) => compareText(a.ident, b.ident));
  if (field === "minutes") {
    byIdent.sort((a, b) => direction * (a.minutes - b.minutes));
  } else if (field === "category") {
    byIdent.sort((a, b) => direction * compareText(a.category, b.category));
  } else if (order === "desc") {
    return entries.slice().sort((a, b) => -compareText(a.ident, b.ident));
  }
  return byIdent;
}

function aggregatedCategories(entries) {
  const buckets = new Map();
  for (const activity of entries) {
    const previous = buckets.get(activity.category);
    if (previous === undefined) {
      buckets.set(activity.category, [activity.minutes, 1]);
    } else {
      buckets.set(activity.category,
        [previous[0] + activity.minutes, previous[1] + 1]);
    }
  }
  const rows = Array.from(buckets.entries()).map(
    (entry) => [entry[0], entry[1][0], entry[1][1]]
  );
  rows.sort((left, right) => {
    if (left[1] !== right[1]) {
      return right[1] - left[1];
    }
    return compareText(left[0], right[0]);
  });
  return rows;
}

function topCategories(entries, limit) {
  const groups = aggregatedCategories(entries);
  return { groups, selected: groups.slice(0, limit) };
}

function queryRows(entries, category, low, high, field, order, limit) {
  const selected = select(entries, category, low, high);
  const ordered = sortEntries(selected, field, order);
  return { matched: ordered.length, rows: ordered.slice(0, limit) };
}

module.exports = {
  select,
  sortEntries,
  aggregatedCategories,
  topCategories,
  queryRows,
};

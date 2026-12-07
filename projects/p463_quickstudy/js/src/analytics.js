"use strict";

const store = require("./store");

function stats() {
  const count = store.size();
  let totalMinutes = 0;
  let totalRating = 0;
  for (const record of store.state.items) {
    totalMinutes += record.minutes;
    totalRating += record.rating;
  }
  let medianX2 = 0;
  if (count > 0) {
    const ordered = store.state.items.slice();
    ordered.sort((left, right) => left.minutes - right.minutes);
    const middle = Math.floor(count / 2);
    if (count % 2 === 1) {
      medianX2 = ordered[middle].minutes * 2;
    } else {
      medianX2 = ordered[middle - 1].minutes + ordered[middle].minutes;
    }
  }
  const avgRating = count > 0 ? Math.floor((totalRating * 100) / count) : 0;
  const lines = ["STATS " + count + "|" + avgRating + "|" + medianX2 + "|" + totalMinutes];
  const groups = new Map();
  for (const record of store.state.items) {
    if (!groups.has(record.category)) {
      groups.set(record.category, { count: 0, rating: 0 });
    }
    const group = groups.get(record.category);
    group.count += 1;
    group.rating += record.rating;
  }
  const categories = Array.from(groups.keys()).sort();
  for (const category of categories) {
    const group = groups.get(category);
    const categoryAvg = Math.floor((group.rating * 100) / group.count);
    lines.push("CAT " + category + "|" + group.count + "|" + categoryAvg);
  }
  return lines;
}

module.exports = { stats };

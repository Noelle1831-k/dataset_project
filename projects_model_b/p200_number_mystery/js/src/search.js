"use strict";

function matches(entry, minimum, maximum, parity) {
  if (entry.value < minimum || entry.value > maximum) {
    return false;
  }
  if (parity === "any") {
    return true;
  }
  const isEven = entry.value % 2 === 0;
  if (parity === "even") {
    return isEven;
  }
  return !isEven;
}

function compareEntries(left, right, order) {
  if (left.value !== right.value) {
    return order === "desc" ? right.value - left.value : left.value - right.value;
  }
  return left.ident - right.ident;
}

function sortEntries(entries, order) {
  const ordered = entries.slice();
  ordered.sort((left, right) => compareEntries(left, right, order));
  return ordered;
}

function filterEntries(entries, minimum, maximum, parity, order, top) {
  const selected = entries.filter((entry) => matches(entry, minimum, maximum, parity));
  const ordered = sortEntries(selected, order);
  const sliced = top > 0 ? ordered.slice(0, top) : ordered;
  let sum = 0;
  for (const entry of sliced) {
    sum += entry.value;
  }
  return { entries: sliced, sum, top: top > 0 ? top : 0 };
}

module.exports = { matches, compareEntries, sortEntries, filterEntries };

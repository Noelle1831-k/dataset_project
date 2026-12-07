"use strict";

function comparePath(left, right) {
  if (left.path < right.path) {
    return -1;
  }
  if (left.path > right.path) {
    return 1;
  }
  return 0;
}

function matches(entry, kind, minimum) {
  if (entry.kind !== kind) {
    return false;
  }
  return entry.size >= minimum;
}

function filterEntries(entries, kind, minimum) {
  return entries
    .filter((entry) => matches(entry, kind, minimum))
    .sort(comparePath);
}

function topEntries(entries, limit) {
  return entries
    .slice()
    .sort((left, right) => {
      if (left.size !== right.size) {
        return right.size - left.size;
      }
      return comparePath(left, right);
    })
    .slice(0, limit);
}

function largestEntry(entries) {
  const ranked = topEntries(entries, 1);
  return ranked.length > 0 ? ranked[0] : undefined;
}

module.exports = { comparePath, matches, filterEntries, topEntries, largestEntry };

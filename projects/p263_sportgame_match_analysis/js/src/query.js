"use strict";

function filterMatches(store, sport, minimumRating) {
  const result = [];
  for (const record of store.all()) {
    if (sport !== null && record.sport !== sport) {
      continue;
    }
    if (minimumRating !== null && record.rating < minimumRating) {
      continue;
    }
    result.push(record);
  }
  return result;
}

function sortedById(matches) {
  const ordered = matches.slice();
  ordered.sort((left, right) => {
    if (left.id < right.id) {
      return -1;
    }
    if (left.id > right.id) {
      return 1;
    }
    return 0;
  });
  return ordered;
}

function listMatches(store, sport, minimumRating) {
  return sortedById(filterMatches(store, sport, minimumRating));
}

function countMatches(store, sport) {
  let total = 0;
  for (const record of store.all()) {
    if (sport === null || record.sport === sport) {
      total += 1;
    }
  }
  return total;
}

module.exports = { countMatches, filterMatches, listMatches, sortedById };

'use strict';

function precedes(left, right) {
  if (left[1] !== right[1]) {
    return left[1] > right[1];
  }
  if (left[0] !== right[0]) {
    return left[0] < right[0];
  }
  return false;
}

function sortRanked(items) {
  const acc = [];
  items.forEach((pair) => {
    acc.push(pair);
    let pos = acc.length - 1;
    while (pos > 0) {
      const cur = acc[pos];
      const prev = acc[pos - 1];
      if (!precedes(cur, prev)) {
        break;
      }
      acc[pos] = prev;
      acc[pos - 1] = cur;
      pos -= 1;
    }
  });
  return acc;
}

function trim(sortedItems, k) {
  if (k <= 0) {
    return [];
  }
  if (k >= sortedItems.length) {
    return sortedItems;
  }
  return sortedItems.slice(0, k);
}

function rankLines(items, k) {
  const ranked = trim(sortRanked(items), k);
  const lines = [];
  let pos = 1;
  for (const entry of ranked) {
    lines.push('R ' + String(pos) + ' ' + entry[0] + ' ' + String(entry[1]));
    pos += 1;
  }
  return lines;
}

module.exports = { precedes, sortRanked, trim, rankLines };

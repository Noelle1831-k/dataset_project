"use strict";

function lowerBound(records, target) {
  let low = 0;
  let high = records.length;
  while (low < high) {
    const mid = low + Math.floor((high - low) / 2);
    if (records[mid].day < target) {
      low = mid + 1;
    } else {
      high = mid;
    }
  }
  return low;
}

function filterRange(store, sym, startDay, endDay) {
  const rows = [];
  const ordered = store.sortedRecords();
  let index = lowerBound(ordered, startDay);
  while (index < ordered.length) {
    const rec = ordered[index];
    if (rec.day > endDay) {
      break;
    }
    if (sym === "*" || rec.sym === sym) {
      rows.push(Object.assign({}, rec));
    }
    index += 1;
  }
  return rows;
}

module.exports = { lowerBound, filterRange };

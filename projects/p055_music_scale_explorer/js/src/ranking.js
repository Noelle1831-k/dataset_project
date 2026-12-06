"use strict";

function rankCompare(left, right) {
  if (left.plays !== right.plays) {
    return right.plays - left.plays;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function insertionSort(scales) {
  const arr = scales.slice();
  let i = 1;
  while (i < arr.length) {
    const cur = arr[i];
    let j = i - 1;
    while (j >= 0 && rankCompare(arr[j], cur) > 0) {
      arr[j + 1] = arr[j];
      j -= 1;
    }
    arr[j + 1] = cur;
    i += 1;
  }
  return arr;
}

function topK(store, k) {
  const ordered = insertionSort(store.allScales());
  let limit = k;
  if (limit > ordered.length) {
    limit = ordered.length;
  }
  const lines = [];
  let rank = 1;
  while (rank <= limit) {
    const scale = ordered[rank - 1];
    lines.push("TOP " + String(rank) + " " + scale.id + " " + String(scale.plays));
    rank += 1;
  }
  lines.push("END " + String(limit));
  return { count: limit, lines };
}

module.exports = { rankCompare, insertionSort, topK };

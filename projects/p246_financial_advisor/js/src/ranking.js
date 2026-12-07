"use strict";

// Deterministic multi-key ranking with explicit tie-breaking.

function compareRank(a, b) {
  if (a.score !== b.score) {
    return a.score > b.score ? -1 : 1;
  }
  if (a.capital !== b.capital) {
    return a.capital > b.capital ? -1 : 1;
  }
  if (a.cid !== b.cid) {
    return a.cid < b.cid ? -1 : 1;
  }
  return 0;
}

function insertionSort(items) {
  let i = 1;
  while (i < items.length) {
    let j = i;
    while (j > 0 && compareRank(items[j - 1], items[j]) > 0) {
      const tmp = items[j - 1];
      items[j - 1] = items[j];
      items[j] = tmp;
      j -= 1;
    }
    i += 1;
  }
  return items;
}

function topK(store, k) {
  const pool = [];
  for (const cl of store.clients) {
    if (!cl.active) {
      continue;
    }
    if (cl.score <= 0) {
      continue;
    }
    pool.push(cl);
  }
  insertionSort(pool);
  if (k >= pool.length) {
    return pool;
  }
  return pool.slice(0, k);
}

function rankPositions(store) {
  const ordered = [];
  for (const cl of store.clients) {
    if (cl.active) {
      ordered.push(cl);
    }
  }
  insertionSort(ordered);
  const result = [];
  let pos = 1;
  for (const cl of ordered) {
    result.push([pos, cl]);
    pos += 1;
  }
  return result;
}

function bestWorst(store) {
  const ordered = [];
  for (const cl of store.clients) {
    if (cl.active) {
      ordered.push(cl);
    }
  }
  if (ordered.length === 0) {
    return [null, null];
  }
  insertionSort(ordered);
  return [ordered[0].cid, ordered[ordered.length - 1].cid];
}

module.exports = {
  compareRank,
  insertionSort,
  topK,
  rankPositions,
  bestWorst,
};

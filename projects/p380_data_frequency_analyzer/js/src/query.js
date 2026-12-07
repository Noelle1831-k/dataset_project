function lowerBound(arr, target) {
  let low = 0;
  let high = arr.length;
  while (low < high) {
    const mid = Math.floor((low + high) / 2);
    if (arr[mid] < target) {
      low = mid + 1;
    } else {
      high = mid;
    }
  }
  return low;
}

function upperBound(arr, target) {
  let low = 0;
  let high = arr.length;
  while (low < high) {
    const mid = Math.floor((low + high) / 2);
    if (arr[mid] <= target) {
      low = mid + 1;
    } else {
      high = mid;
    }
  }
  return low;
}

function freqTable(ds, low, high) {
  const ordered = ds.values.slice().sort((a, b) => a - b);
  const begin = low === null ? 0 : lowerBound(ordered, low);
  const end = high === null ? ordered.length : upperBound(ordered, high);
  const table = [];
  let i = begin;
  while (i < end) {
    const value = ordered[i];
    let count = 0;
    while (i < end && ordered[i] === value) {
      count += 1;
      i += 1;
    }
    table.push([value, count]);
  }
  return { table, matched: end - begin };
}

function findFirst(ds, value) {
  let i = 0;
  while (i < ds.values.length) {
    if (ds.values[i] === value) {
      return i;
    }
    i += 1;
  }
  return -1;
}

function countDistinct(ds) {
  if (ds.values.length === 0) {
    return 0;
  }
  const ordered = ds.values.slice().sort((a, b) => a - b);
  let total = 1;
  let i = 1;
  while (i < ordered.length) {
    if (ordered[i] !== ordered[i - 1]) {
      total += 1;
    }
    i += 1;
  }
  return total;
}

function listDatasets(app) {
  return app.sets.map((ds) => ds.name);
}

module.exports = { lowerBound, upperBound, freqTable, findFirst, countDistinct, listDatasets };

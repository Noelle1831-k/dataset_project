function rangeStats(store, r1, c1, r2, c2) {
  if (!store.inBounds(r1, c1) || !store.inBounds(r2, c2)) {
    return null;
  }
  const top = Math.min(r1, r2);
  const bottom = Math.max(r1, r2);
  const left = Math.min(c1, c2);
  const right = Math.max(c1, c2);
  let count = 0;
  let total = 0;
  let smallest = 0;
  let largest = 0;
  for (let r = top; r <= bottom; r += 1) {
    for (let c = left; c <= right; c += 1) {
      const value = store.get(r, c);
      if (value === 0) {
        continue;
      }
      count += 1;
      total += value;
      if (smallest === 0 || value < smallest) {
        smallest = value;
      }
      if (value > largest) {
        largest = value;
      }
    }
  }
  return [count, total, smallest, largest];
}

function nextValue(store) {
  if (store.path.length === 0) {
    return 1;
  }
  const last = store.path[store.path.length - 1];
  const value = store.get(last.r, last.c) + 1;
  if (value > store.target) {
    return 0;
  }
  return value;
}

function candidateCells(store) {
  const expected = nextValue(store);
  const result = [];
  if (expected === 0) {
    return result;
  }
  for (let r = 1; r <= store.rows; r += 1) {
    for (let c = 1; c <= store.cols; c += 1) {
      if (store.get(r, c) !== expected) {
        continue;
      }
      if (store.pathContains(r, c)) {
        continue;
      }
      result.push({ r, c, value: expected });
    }
  }
  return result;
}

function mobility(store, r, c, following) {
  if (following <= 0 || following > store.target) {
    return 0;
  }
  let count = 0;
  const directions = [[-1, 0], [1, 0], [0, -1], [0, 1]];
  for (let index = 0; index < directions.length; index += 1) {
    const nr = r + directions[index][0];
    const nc = c + directions[index][1];
    if (!store.inBounds(nr, nc)) {
      continue;
    }
    if (store.pathContains(nr, nc)) {
      continue;
    }
    if (store.get(nr, nc) === following) {
      count += 1;
    }
  }
  return count;
}

function countOccupied(store) {
  let count = 0;
  for (let r = 1; r <= store.rows; r += 1) {
    for (let c = 1; c <= store.cols; c += 1) {
      if (store.get(r, c) > 0) {
        count += 1;
      }
    }
  }
  return count;
}

module.exports = {
  rangeStats,
  nextValue,
  candidateCells,
  mobility,
  countOccupied,
};

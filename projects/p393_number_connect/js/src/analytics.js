function isComplete(store) {
  if (!store.initialized) {
    return false;
  }
  return store.path.length === store.target;
}

function pathScore(store) {
  const length = store.path.length;
  let total = 100 * length + store.pathSum();
  if (isComplete(store)) {
    total += 1000;
  }
  return total;
}

function placedCount(store) {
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

function occupiedAverage(store) {
  let count = 0;
  let total = 0;
  for (let r = 1; r <= store.rows; r += 1) {
    for (let c = 1; c <= store.cols; c += 1) {
      const value = store.get(r, c);
      if (value > 0) {
        count += 1;
        total += value;
      }
    }
  }
  if (count === 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function statsLine(store, hist) {
  const placed = placedCount(store);
  const complete = isComplete(store) ? 1 : 0;
  const average = occupiedAverage(store);
  return [
    store.rows,
    store.cols,
    store.target,
    placed,
    store.path.length,
    hist.steps,
    hist.undos,
    pathScore(store),
    complete,
    average,
  ];
}

module.exports = {
  isComplete,
  pathScore,
  placedCount,
  occupiedAverage,
  statsLine,
};

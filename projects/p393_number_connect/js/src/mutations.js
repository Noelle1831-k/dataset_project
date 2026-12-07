function applySet(store, hist, r, c, value) {
  if (!store.initialized) {
    return "ERR NO_INIT";
  }
  if (!store.inBounds(r, c)) {
    return "ERR RANGE";
  }
  if (store.pathContains(r, c)) {
    return "ERR IN_PATH";
  }
  if (value < 0 || value > store.target) {
    return "ERR RANGE";
  }
  const oldValue = store.get(r, c);
  if (value === 0 && oldValue === 0) {
    return "ERR NOT_FOUND";
  }
  if (!hist.canPush()) {
    return "ERR HISTORY_FULL";
  }
  store.put(r, c, value);
  hist.recordSet(r, c, oldValue);
  return null;
}

function applyStep(store, hist, r, c) {
  if (!store.initialized) {
    return "ERR NO_INIT";
  }
  if (!store.inBounds(r, c)) {
    return "ERR RANGE";
  }
  if (store.path.length >= store.target) {
    return "ERR COMPLETE";
  }
  const value = store.get(r, c);
  if (value === 0) {
    return "ERR NOT_FOUND";
  }
  if (store.path.length === 0) {
    if (value !== 1) {
      return "ERR INVALID_MOVE";
    }
  } else {
    const last = store.path[store.path.length - 1];
    const distance = Math.abs(last.r - r) + Math.abs(last.c - c);
    const expected = store.get(last.r, last.c) + 1;
    if (distance !== 1 || value !== expected) {
      return "ERR INVALID_MOVE";
    }
  }
  if (!hist.canPush()) {
    return "ERR HISTORY_FULL";
  }
  if (!store.pushPath(r, c)) {
    return "ERR PATH_FULL";
  }
  hist.recordStep(r, c, value);
  return null;
}

module.exports = { applySet, applyStep };

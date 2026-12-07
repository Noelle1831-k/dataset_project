const MAX_SETS = 64;

class Dataset {
  constructor(name, cap) {
    this.name = name;
    this.cap = cap;
    this.values = [];
  }
}

class App {
  constructor() {
    this.sets = [];
    this.hist = [];
  }
}

function findDs(app, name) {
  let idx = 0;
  while (idx < app.sets.length) {
    if (app.sets[idx].name === name) {
      return idx;
    }
    idx += 1;
  }
  return -1;
}

function createDs(app, name, cap) {
  if (app.sets.length >= MAX_SETS) {
    return -1;
  }
  const ds = new Dataset(name, cap);
  app.sets.push(ds);
  return app.sets.length - 1;
}

function removeDs(app, index) {
  if (index < 0 || index >= app.sets.length) {
    return null;
  }
  const removed = app.sets[index];
  app.sets.splice(index, 1);
  return removed;
}

function insertAt(ds, index, value) {
  const n = ds.values.length;
  if (index < 0 || index > n) {
    return false;
  }
  ds.values.push(value);
  let i = n;
  while (i > index) {
    ds.values[i] = ds.values[i - 1];
    i -= 1;
  }
  ds.values[index] = value;
  return true;
}

function removeAt(ds, index) {
  const n = ds.values.length;
  if (index < 0 || index >= n) {
    return null;
  }
  const old = ds.values[index];
  let i = index;
  while (i < n - 1) {
    ds.values[i] = ds.values[i + 1];
    i += 1;
  }
  ds.values.pop();
  return old;
}

function setAt(ds, index, value) {
  if (index < 0 || index >= ds.values.length) {
    return null;
  }
  const old = ds.values[index];
  ds.values[index] = value;
  return old;
}

module.exports = { MAX_SETS, Dataset, App, findDs, createDs, removeDs, insertAt, removeAt, setAt };

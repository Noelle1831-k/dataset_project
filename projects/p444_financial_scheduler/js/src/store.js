const CAPACITY = 2000;

class Entry {
  constructor(ident, kind, amount, day, category) {
    this.id = ident;
    this.kind = kind;
    this.amount = amount;
    this.day = day;
    this.category = category;
  }

  clone() {
    return new Entry(this.id, this.kind, this.amount, this.day, this.category);
  }

  line() {
    return `${this.id} ${this.kind} ${this.amount} ${this.day} ${this.category}`;
  }
}

function makeStore() {
  return { rows: new Map(), capacity: CAPACITY };
}

function rowCount(store) {
  return store.rows.size;
}

function hasRoom(store) {
  return rowCount(store) < store.capacity;
}

function findRow(store, ident) {
  return store.rows.get(ident);
}

function putRow(store, entry) {
  store.rows.set(entry.id, entry);
}

function dropRow(store, ident) {
  const old = store.rows.get(ident);
  if (old !== undefined) {
    store.rows.delete(ident);
    return old;
  }
  return null;
}

function allRows(store) {
  return Array.from(store.rows.values());
}

module.exports = {
  Entry,
  makeStore,
  rowCount,
  hasRoom,
  findRow,
  putRow,
  dropRow,
  allRows,
};

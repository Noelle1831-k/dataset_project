const { Entry, findRow, putRow, dropRow, hasRoom } = require("./store");

function addEntry(store, ident, kind, amount, day, category) {
  if (findRow(store, ident) !== undefined) {
    return ["DUP", null];
  }
  if (!hasRoom(store)) {
    return ["CAPACITY", null];
  }
  const entry = new Entry(ident, kind, amount, day, category);
  putRow(store, entry);
  const record = { op: "ADD", id: ident, prev: null };
  return ["OK", record];
}

function updateEntry(store, ident, amount, day, category) {
  const old = findRow(store, ident);
  if (old === undefined) {
    return ["NOTFOUND", null];
  }
  const previous = old.clone();
  old.amount = amount;
  old.day = day;
  old.category = category;
  const record = { op: "UPDATE", id: ident, prev: previous };
  return ["OK", record];
}

function deleteEntry(store, ident) {
  const old = dropRow(store, ident);
  if (old === null) {
    return ["NOTFOUND", null];
  }
  const record = { op: "DELETE", id: ident, prev: old };
  return ["OK", record];
}

module.exports = { addEntry, updateEntry, deleteEntry };

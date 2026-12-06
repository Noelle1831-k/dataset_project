function makeTransaction(ident, typ, amount, category, date) {
  return {
    id: ident,
    type: typ,
    amount,
    category,
    date,
  };
}

function addTransaction(store, history, ident, typ, amount, category, date) {
  const item = makeTransaction(ident, typ, amount, category, date);
  if (!store.insert(item)) {
    return "DUP_ID";
  }
  history.recordAdd(ident);
  return "OK";
}

function updateTransaction(store, history, ident, typ, amount, category, date) {
  const before = store.find(ident);
  if (before === null) {
    return "NOT_FOUND";
  }
  const item = makeTransaction(ident, typ, amount, category, date);
  if (!store.replace(item)) {
    return "NOT_FOUND";
  }
  history.recordChange("UPDATE", before);
  return "OK";
}

function deleteTransaction(store, history, ident) {
  const before = store.remove(ident);
  if (before === null) {
    return "NOT_FOUND";
  }
  history.recordChange("DEL", before);
  return "OK";
}

function applyUndo(store, history) {
  const action = history.undo();
  if (action === null) {
    return null;
  }
  if (action.kind === "ADD") {
    store.remove(action.id);
  } else if (action.kind === "UPDATE" || action.kind === "DEL") {
    store.restore(action.before);
  }
  return { kind: action.kind, id: action.id };
}

function transactionCount(store) {
  let total = 0;
  for (const item of store.items.values()) {
    total += 1;
  }
  return total;
}

module.exports = {
  makeTransaction,
  addTransaction,
  updateTransaction,
  deleteTransaction,
  applyUndo,
  transactionCount,
};

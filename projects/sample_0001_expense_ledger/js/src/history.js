"use strict";

function recordAction(store, kind, expenseId) {
  store.undoStack.push({ kind: kind, expenseId: expenseId });
}

function undoDepth(store) {
  return store.undoStack.length;
}

function revertLastAction(store) {
  if (store.undoStack.length === 0) {
    return ["ERR EMPTY_UNDO"];
  }
  const action = store.undoStack.pop();
  const exp = store.getExpense(action.expenseId);
  if (exp === undefined) {
    return ["ERR NOT_FOUND"];
  }
  if (action.kind === "ADD") {
    exp.active = false;
    store.applyDelta(exp.category, -exp.cents, -1);
    return [`OK UNDO ADD ${exp.id}`];
  } else {
    exp.active = true;
    store.applyDelta(exp.category, exp.cents, 1);
    return [`OK UNDO DEL ${exp.id}`];
  }
}

module.exports = { recordAction, undoDepth, revertLastAction };

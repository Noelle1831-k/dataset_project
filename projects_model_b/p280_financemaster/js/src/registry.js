"use strict";

const { STATUS_OK, STATUS_VOID, STATUS_LABELS } = require("./domain");

function createRegistry() {
  const items = [];
  let nextId = 1;

  function add(kind, amount, turn) {
    const action = { id: nextId, kind, amount, turn, status: STATUS_OK };
    nextId += 1;
    items.push(action);
    return action;
  }

  function count() {
    return items.length;
  }

  function activeCount() {
    return items.filter((item) => item.status === STATUS_OK).length;
  }

  function find(actionId) {
    for (const item of items) {
      if (item.id === actionId) {
        return item;
      }
    }
    return undefined;
  }

  function activeItems() {
    return items.filter((item) => item.status === STATUS_OK);
  }

  function activeTotal() {
    return activeItems().reduce((total, item) => total + item.amount, 0);
  }

  function voidLast(n) {
    if (n < 1) {
      return -1;
    }
    const indices = [];
    for (let i = items.length - 1; i >= 0 && indices.length < n; i -= 1) {
      if (items[i].status === STATUS_OK) {
        indices.push(i);
      }
    }
    if (indices.length < n) {
      return -1;
    }
    for (const index of indices) {
      items[index].status = STATUS_VOID;
    }
    return n;
  }

  function label(action) {
    return STATUS_LABELS[action.status];
  }

  return { items, add, count, activeCount, find, activeItems, activeTotal,
    voidLast, label };
}

module.exports = { createRegistry };

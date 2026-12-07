"use strict";

const { DomainError } = require("./domain");

function createRegistry() {
  const items = new Map();

  function size() {
    return items.size;
  }

  function contains(wid) {
    return items.has(wid);
  }

  function get(wid) {
    if (!items.has(wid)) {
      throw new DomainError("NOT_FOUND");
    }
    return items.get(wid);
  }

  function add(workspace) {
    if (items.has(workspace.wid)) {
      throw new DomainError("DUPLICATE");
    }
    items.set(workspace.wid, workspace);
    return workspace;
  }

  function replace(workspace) {
    if (!items.has(workspace.wid)) {
      throw new DomainError("NOT_FOUND");
    }
    items.set(workspace.wid, workspace);
    return workspace;
  }

  function remove(wid) {
    const workspace = get(wid);
    items.delete(wid);
    return workspace;
  }

  function ordered() {
    return Array.from(items.values()).sort((left, right) => {
      if (left.wid < right.wid) return -1;
      if (left.wid > right.wid) return 1;
      return 0;
    });
  }

  function totals() {
    let seats = 0;
    let occupied = 0;
    for (const workspace of items.values()) {
      seats += workspace.seats;
      occupied += workspace.occupied;
    }
    return { count: items.size, seats, occupied };
  }

  return { size, contains, get, add, replace, remove, ordered, totals };
}

module.exports = { createRegistry };

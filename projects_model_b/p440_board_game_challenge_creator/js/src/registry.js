"use strict";

const { copyChallenge } = require("./domain");

// Indexed repository with revision tracking and deep snapshots.
function createRegistry() {
  const items = new Map();
  let rev = 0;

  function add(challenge) {
    if (items.has(challenge.cid)) {
      return "DUPLICATE";
    }
    items.set(challenge.cid, challenge);
    rev += 1;
    return "";
  }

  function get(cid) {
    return items.get(cid);
  }

  function has(cid) {
    return items.has(cid);
  }

  function size() {
    return items.size;
  }

  function ids() {
    return Array.from(items.keys()).sort();
  }

  function all() {
    const rows = [];
    for (const cid of ids()) {
      rows.push(items.get(cid));
    }
    return rows;
  }

  function bump() {
    rev += 1;
    return rev;
  }

  function snapshot() {
    const frozen = new Map();
    for (const [cid, challenge] of items.entries()) {
      frozen.set(cid, copyChallenge(challenge));
    }
    return { rev, items: frozen };
  }

  function restore(state) {
    items.clear();
    for (const [cid, challenge] of state.items.entries()) {
      items.set(cid, challenge);
    }
    rev = state.rev;
  }

  function getRev() {
    return rev;
  }

  return { add, get, has, size, ids, all, bump, snapshot, restore, getRev };
}

module.exports = { createRegistry };

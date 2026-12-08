"use strict";

const domain = require("./domain");

function idCompare(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function createRegistry() {
  const characters = new Map();
  let createdTotal = 0;
  let removedTotal = 0;

  function add(character) {
    if (characters.has(character.id)) return false;
    characters.set(character.id, character);
    createdTotal += 1;
    return true;
  }

  function get(ident) {
    return characters.get(ident) ?? null;
  }

  function remove(ident) {
    if (!characters.has(ident)) return false;
    characters.delete(ident);
    removedTotal += 1;
    return true;
  }

  function all() {
    return Array.from(characters.values())
      .sort((left, right) => idCompare(left.id, right.id));
  }

  function count() {
    return characters.size;
  }

  function snapshot() {
    const copy = {};
    for (const [key, value] of characters.entries()) {
      copy[key] = domain.cloneCharacter(value);
    }
    return copy;
  }

  function restore(snapshotState) {
    characters.clear();
    for (const key of Object.keys(snapshotState)) {
      characters.set(key, domain.cloneCharacter(snapshotState[key]));
    }
  }

  return {
    add, get, remove, all, count, snapshot, restore,
    totals: () => ({ createdTotal, removedTotal }),
  };
}

module.exports = { createRegistry, idCompare };

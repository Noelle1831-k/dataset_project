"use strict";

const { fail } = require("./lexer");

function createRegistry() {
  const items = new Map();
  let mutations = 0;

  function add(character) {
    if (items.has(character.cid)) {
      return fail("DUPLICATE");
    }
    items.set(character.cid, character);
    mutations += 1;
    return character;
  }

  function get(cid) {
    const character = items.get(cid);
    if (character === undefined) {
      return fail("NOT_FOUND");
    }
    return character;
  }

  function noteMutation() {
    mutations += 1;
  }

  function size() {
    return items.size;
  }

  function ordered() {
    return Array.from(items.values()).sort((left, right) =>
      left.cid < right.cid ? -1 : left.cid > right.cid ? 1 : 0
    );
  }

  function roleCounts() {
    const counts = {};
    for (const hero of items.values()) {
      counts[hero.role] = (counts[hero.role] || 0) + 1;
    }
    return counts;
  }

  function rolesPresent() {
    return Object.keys(roleCounts()).sort();
  }

  function membersOf(role) {
    return ordered().filter((hero) => hero.role === role);
  }

  function mutationCount() {
    return mutations;
  }

  return {
    items,
    add,
    get,
    noteMutation,
    size,
    ordered,
    roleCounts,
    rolesPresent,
    membersOf,
    mutationCount,
  };
}

module.exports = { createRegistry };

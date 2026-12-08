"use strict";

const { MAX_MEMBERS } = require("./domain");

function createRegistry() {
  // Map preserves insertion order, but every read path sorts by id.
  const items = new Map();
  let registered = 0;
  let removed = 0;

  const ids = () => Array.from(items.keys()).sort();

  return {
    size() {
      return items.size;
    },
    has(ident) {
      return items.has(ident);
    },
    get(ident) {
      return items.has(ident) ? items.get(ident) : null;
    },
    add(member) {
      if (items.size >= MAX_MEMBERS) {
        return "TOO_MANY";
      }
      if (items.has(member.ident)) {
        return "DUPLICATE";
      }
      items.set(member.ident, member);
      registered += 1;
      return null;
    },
    replace(member) {
      items.set(member.ident, member);
    },
    remove(ident) {
      if (!items.has(ident)) {
        return null;
      }
      const member = items.get(ident);
      items.delete(ident);
      removed += 1;
      return member;
    },
    restore(member) {
      items.set(member.ident, member);
    },
    discard(ident) {
      items.delete(ident);
    },
    ids,
    members() {
      return ids().map((ident) => items.get(ident));
    },
    columnSums() {
      let atk = 0;
      let guard = 0;
      let sup = 0;
      for (const member of items.values()) {
        atk += member.atk;
        guard += member.def;
        sup += member.sup;
      }
      return { atk, def: guard, sup };
    },
    counters() {
      return { registered, removed };
    },
  };
}

module.exports = { createRegistry };

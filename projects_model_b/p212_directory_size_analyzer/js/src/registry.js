"use strict";

const domain = require("./domain");
const lex = require("./lexer");

function byId(a, b) {
  if (a.id < b.id) return -1;
  if (a.id > b.id) return 1;
  return 0;
}

function createRegistry() {
  const items = new Map();
  let total = 0;

  return {
    count() {
      return items.size;
    },

    get(id) {
      return items.get(id);
    },

    require(id) {
      const entity = items.get(id);
      if (entity === undefined) {
        throw new lex.ParseError("NOT_FOUND", "unknown id " + id);
      }
      return entity;
    },

    add(entity) {
      if (items.has(entity.id)) {
        throw new lex.ParseError("EXISTS", "duplicate id " + entity.id);
      }
      if (items.size >= domain.MAX_ENTITIES) {
        throw new lex.ParseError("LIMIT", "registry is full");
      }
      items.set(entity.id, domain.cloneEntity(entity));
      total += entity.bytes;
    },

    replace(entity) {
      const old = this.require(entity.id);
      total = total - old.bytes + entity.bytes;
      items.set(entity.id, domain.cloneEntity(entity));
    },

    remove(id) {
      const entity = this.require(id);
      total -= entity.bytes;
      items.delete(id);
      return entity;
    },

    snapshot() {
      return Array.from(items.values()).map(domain.cloneEntity);
    },

    restore(snapshot) {
      items.clear();
      total = 0;
      for (const entity of snapshot) {
        items.set(entity.id, domain.cloneEntity(entity));
        total += entity.bytes;
      }
    },

    sortedEntities() {
      return Array.from(items.values()).sort(byId);
    },

    totalBytes() {
      return total;
    },
  };
}

module.exports = { createRegistry };

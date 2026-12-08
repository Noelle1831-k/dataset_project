"use strict";

const { DomainError, cloneCombatant } = require("./domain");

function createRegistry() {
  const items = new Map();
  let turn = 0;

  function add(entity) {
    if (items.has(entity.ident)) throw new DomainError("DUP");
    items.set(entity.ident, entity);
    turn += 1;
  }

  function get(ident) {
    return items.get(ident.toLowerCase()) || null;
  }

  function requireEntity(ident) {
    const entity = get(ident);
    if (entity === null) throw new DomainError("NOT_FOUND");
    return entity;
  }

  function remove(ident) {
    const entity = requireEntity(ident);
    items.delete(entity.ident);
    turn += 1;
    return entity;
  }

  function all() {
    return Array.from(items.keys()).sort().map((key) => items.get(key));
  }

  function snapshot() {
    const clones = new Map();
    for (const key of Array.from(items.keys()).sort()) {
      clones.set(key, cloneCombatant(items.get(key)));
    }
    return { turn, clones };
  }

  function restore(image) {
    turn = image.turn;
    items.clear();
    for (const [key, entity] of image.clones.entries()) {
      items.set(key, cloneCombatant(entity));
    }
  }

  function aggregate() {
    const counts = { entities: 0, up: 0, down: 0, kills: 0, bounty: 0 };
    for (const entity of items.values()) {
      counts.entities += 1;
      counts[entity.status === "up" ? "up" : "down"] += 1;
      counts.kills += entity.kills;
      counts.bounty += entity.bounty;
    }
    return counts;
  }

  return { add, get, require: requireEntity, remove, all, snapshot, restore, aggregate };
}

module.exports = { createRegistry };

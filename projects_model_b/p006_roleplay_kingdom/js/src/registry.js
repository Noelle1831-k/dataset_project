"use strict";

function pairKey(left, right) {
  return left < right ? `${left}|${right}` : `${right}|${left}`;
}

function createRegistry(capacity = 128) {
  const items = [];
  const byId = new Map();
  const relations = new Map();

  function add(kingdom) {
    if (byId.has(kingdom.kid)) return "DUPLICATE";
    if (items.length >= capacity) return "LIMIT";
    items.push(kingdom);
    byId.set(kingdom.kid, kingdom);
    return null;
  }

  function get(kid) {
    return byId.get(kid);
  }

  function all() {
    return items;
  }

  function relationSet(left, right, stance) {
    const key = pairKey(left, right);
    if (stance === "neutral") relations.delete(key);
    else relations.set(key, stance);
  }

  function relationGet(left, right) {
    return relations.get(pairKey(left, right)) || "neutral";
  }

  function relationCounts(kid) {
    let allies = 0;
    let wars = 0;
    for (const [key, stance] of relations.entries()) {
      const [left, right] = key.split("|");
      if (kid === left || kid === right) {
        if (stance === "ally") allies += 1;
        if (stance === "war") wars += 1;
      }
    }
    return { allies, wars };
  }

  function pairCounts() {
    let allies = 0;
    let wars = 0;
    for (const stance of relations.values()) {
      if (stance === "ally") allies += 1;
      if (stance === "war") wars += 1;
    }
    return { allies, wars };
  }

  function snapshot() {
    return { items: items.map((k) => ({ ...k })), relations: new Map(relations) };
  }

  function restore(snap) {
    items.length = 0;
    byId.clear();
    for (const record of snap.items) {
      const copy = { ...record };
      items.push(copy);
      byId.set(copy.kid, copy);
    }
    relations.clear();
    for (const [key, stance] of snap.relations.entries()) relations.set(key, stance);
  }

  return {
    capacity, add, get, all, relationSet, relationGet, relationCounts, pairCounts,
    snapshot, restore,
  };
}

module.exports = { createRegistry };

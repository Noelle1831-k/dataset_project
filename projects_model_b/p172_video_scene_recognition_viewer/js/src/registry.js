"use strict";

const domain = require("./domain");

function createRegistry() {
  const items = new Map();

  function add(scene) {
    if (items.has(scene.ident)) {
      return false;
    }
    items.set(scene.ident, scene);
    return true;
  }

  function replace(scene) {
    if (!items.has(scene.ident)) {
      return false;
    }
    items.set(scene.ident, scene);
    return true;
  }

  function remove(ident) {
    if (!items.has(ident)) {
      return null;
    }
    const scene = items.get(ident);
    items.delete(ident);
    return scene;
  }

  function get(ident) {
    return items.get(ident);
  }

  function count() {
    return items.size;
  }

  function totalDuration() {
    let total = 0;
    for (const scene of items.values()) {
      total += scene.duration;
    }
    return total;
  }

  function listAll() {
    const ordered = Array.from(items.keys()).sort();
    return ordered.map((ident) => items.get(ident));
  }

  function snapshot() {
    const state = {};
    for (const [ident, scene] of items.entries()) {
      state[ident] = domain.sceneRecord(scene);
    }
    return state;
  }

  function restore(state) {
    items.clear();
    for (const ident of Object.keys(state).sort()) {
      items.set(ident, domain.sceneFromRecord(ident, state[ident]));
    }
  }

  return { add, replace, remove, get, count, totalDuration, listAll, snapshot, restore };
}

module.exports = { createRegistry };

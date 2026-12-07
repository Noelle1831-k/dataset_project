"use strict";

// Identifier-indexed body repository with capacity and aggregate helpers.
const domain = require("./domain");

function createRegistry() {
  const bodies = new Map();

  function ensureNew(ident) {
    if (bodies.has(ident)) {
      throw domain.fail(domain.ST_DUP_ID, "duplicate identifier");
    }
    if (bodies.size >= domain.MAX_BODIES) {
      throw domain.fail(domain.ST_CAPACITY, "registry capacity");
    }
  }

  function add(body) {
    ensureNew(body.ident);
    bodies.set(body.ident, body);
  }

  function get(ident) {
    if (!bodies.has(ident)) {
      throw domain.fail(domain.ST_NOT_FOUND, "body not found");
    }
    return bodies.get(ident);
  }

  function replace(body) {
    get(body.ident);
    bodies.set(body.ident, body);
  }

  function remove(ident) {
    const body = get(ident);
    bodies.delete(ident);
    return body;
  }

  function allBodies() {
    return Array.from(bodies.values());
  }

  function snapshot() {
    return Array.from(bodies.values());
  }

  function restore(values) {
    bodies.clear();
    values.forEach((body) => bodies.set(body.ident, body));
  }

  function aggregate() {
    const totals = { mass: 0, momentum: 0, energy: 0 };
    bodies.forEach((body) => {
      totals.mass += body.mass;
      totals.momentum += body.mass * body.v;
      totals.energy += domain.energy(body);
    });
    return totals;
  }

  return { ensureNew, add, get, replace, remove, allBodies,
    snapshot, restore, aggregate, count: () => bodies.size };
}

module.exports = { createRegistry };

"use strict";
// Plain-data contact repository used by snapshots and search.
const { buildAlien } = require("./domain");

function createRegistry() {
  return { items: [], nextId: 1 };
}

function addContact(registry, sector, kind, power, difficulty) {
  const alien = buildAlien(registry.nextId, sector, kind, power, difficulty);
  registry.nextId += 1;
  registry.items.push(alien);
  return alien;
}

function findContact(registry, ident) {
  return registry.items.find((alien) => alien.ident === ident) || null;
}

function activeContacts(registry) {
  return registry.items.filter((alien) => alien.status === "active");
}

function activePower(registry) {
  return activeContacts(registry).reduce((total, alien) => total + alien.power, 0);
}

function sectorCounts(registry) {
  const counts = {};
  for (const alien of activeContacts(registry)) {
    counts[alien.sector] = (counts[alien.sector] || 0) + 1;
  }
  return counts;
}

module.exports = { createRegistry, addContact, findContact, activeContacts,
  activePower, sectorCounts };

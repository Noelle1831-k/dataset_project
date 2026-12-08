"use strict";

const { PRODUCT_ORDER } = require("./domain");

function cloneClient(client) {
  const allocations = {};
  PRODUCT_ORDER.forEach((code) => {
    allocations[code] = client.allocations[code];
  });
  return {
    cid: client.cid,
    name: client.name,
    budget: client.budget,
    risk: client.risk,
    allocations,
  };
}

function createRegistry() {
  const clients = new Map();

  return {
    add(client) {
      clients.set(client.cid, client);
    },

    find(cid) {
      return clients.get(cid);
    },

    count() {
      return clients.size;
    },

    ordered() {
      return Array.from(clients.keys()).sort().map((cid) => clients.get(cid));
    },

    totals() {
      let totalBudget = 0;
      let totalInvested = 0;
      clients.forEach((client) => {
        totalBudget += client.budget;
        totalInvested += PRODUCT_ORDER.reduce(
          (sum, code) => sum + client.allocations[code], 0,
        );
      });
      return { count: clients.size, totalBudget, totalInvested };
    },

    snapshot() {
      return Array.from(clients.values()).map(cloneClient);
    },

    restore(snapshot) {
      clients.clear();
      snapshot.forEach((client) => clients.set(client.cid, cloneClient(client)));
    },
  };
}

module.exports = { createRegistry, cloneClient };

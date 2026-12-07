"use strict";

function newStore() {
  return {
    initialized: false,
    label: "",
    total: 0,
    nodes: new Map(),
    nextOrder: 0,
    history: [],
  };
}

function resetStore(store, label, points) {
  store.initialized = true;
  store.label = label;
  store.total = points;
  store.nodes = new Map();
  store.nextOrder = 0;
  store.history = [];
}

function findNode(store, nodeId) {
  return store.nodes.get(nodeId);
}

function nodeCount(store) {
  return store.nodes.size;
}

function learnedCount(store) {
  let count = 0;
  for (const node of store.nodes.values()) {
    if (node.learned) {
      count += 1;
    }
  }
  return count;
}

function usedPoints(store) {
  let total = 0;
  for (const node of store.nodes.values()) {
    if (node.learned) {
      total += node.cost;
    }
  }
  return total;
}

function remainingPoints(store) {
  return store.total - usedPoints(store);
}

function nodeRecord(node) {
  return {
    id: node.id,
    name: node.name,
    cost: node.cost,
    power: node.power,
    prereq: node.prereq,
    learned: node.learned,
    order: node.order,
  };
}

module.exports = {
  newStore,
  resetStore,
  findNode,
  nodeCount,
  learnedCount,
  usedPoints,
  remainingPoints,
  nodeRecord,
};

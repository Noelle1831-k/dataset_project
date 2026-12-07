"use strict";

const domain = require("./domain");

function createRegistry() {
  let nodes = new Map();

  function reset() {
    nodes = new Map();
  }

  function add(node) {
    nodes.set(node.skillId, node);
  }

  function find(skillId) {
    return nodes.get(skillId) || null;
  }

  function allNodes() {
    return Array.from(nodes.values()).sort((left, right) => {
      if (left.tier !== right.tier) return left.tier - right.tier;
      return left.skillId < right.skillId ? -1 : left.skillId > right.skillId ? 1 : 0;
    });
  }

  function totalNodes() {
    return nodes.size;
  }

  function spentPoints() {
    let total = 0;
    for (const node of nodes.values()) total += node.ranks * node.cost;
    return total;
  }

  function statusCounts() {
    const counts = { maxed: 0, learned: 0, locked: 0, available: 0 };
    for (const node of nodes.values()) {
      const parent = node.prereq === null ? null : find(node.prereq);
      counts[domain.statusOf(node, parent)] += 1;
    }
    return counts;
  }

  function dump() {
    return Array.from(nodes.values()).map((node) => [
      node.skillId, node.tier, node.cost, node.maxRank, node.prereq, node.ranks,
    ]);
  }

  function load(rows) {
    nodes = new Map();
    for (const row of rows) {
      const node = domain.makeNode(row[0], row[1], row[2], row[3], row[4]);
      node.ranks = row[5];
      nodes.set(node.skillId, node);
    }
  }

  return { reset, add, find, allNodes, totalNodes, spentPoints, statusCounts, dump, load };
}

module.exports = { createRegistry };

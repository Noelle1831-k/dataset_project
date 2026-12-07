"use strict";

const { createRegistry } = require("./registry");
const { makeNode, needRanks, prerequisiteReady, statusOf } = require("./domain");

const E_RANGE = "E_RANGE";
const E_STATE = "E_STATE";
const E_DUP = "E_DUP";
const E_NOT_FOUND = "E_NOT_FOUND";
const E_PREREQ = "E_PREREQ";
const E_BUDGET = "E_BUDGET";
const E_RANK = "E_RANK";
const E_DEPENDENT = "E_DEPENDENT";

function createEngine() {
  const registry = createRegistry();
  let initialized = false;
  let budget = 0;

  function init(nextBudget) {
    registry.reset();
    initialized = true;
    budget = nextBudget;
  }

  function remaining() {
    return budget - registry.spentPoints();
  }

  function registerNode(skillId, tier, cost, maxRank, prereq) {
    if (registry.find(skillId) !== null) return { ok: false, code: E_DUP };
    if (prereq !== null) {
      const parent = registry.find(prereq);
      if (parent === null || parent.tier >= tier) return { ok: false, code: E_PREREQ };
    }
    registry.add(makeNode(skillId, tier, cost, maxRank, prereq));
    return { ok: true, code: null };
  }

  function learn(skillId, ranks) {
    const node = registry.find(skillId);
    if (node === null) return { ok: false, code: E_NOT_FOUND };
    if (node.ranks + ranks > node.maxRank) return { ok: false, code: E_RANK };
    const parent = node.prereq === null ? null : registry.find(node.prereq);
    if (!prerequisiteReady(node, parent)) return { ok: false, code: E_PREREQ };
    const charge = ranks * node.cost;
    if (charge > remaining()) return { ok: false, code: E_BUDGET };
    node.ranks += ranks;
    return { ok: true, code: null };
  }

  function unlearn(skillId, ranks) {
    const node = registry.find(skillId);
    if (node === null) return { ok: false, code: E_NOT_FOUND };
    if (ranks > node.ranks) return { ok: false, code: E_RANK };
    for (const child of registry.allNodes()) {
      if (child.prereq === skillId && child.ranks > 0) {
        return { ok: false, code: E_DEPENDENT };
      }
    }
    node.ranks -= ranks;
    return { ok: true, code: null };
  }

  function nodeStatus(node) {
    const parent = node.prereq === null ? null : registry.find(node.prereq);
    return statusOf(node, parent);
  }

  function missingRanks(node) {
    const parent = node.prereq === null ? null : registry.find(node.prereq);
    return needRanks(node, parent);
  }

  function snapshot() {
    return { initialized, budget, nodes: registry.dump() };
  }

  function restore(state) {
    initialized = state.initialized;
    budget = state.budget;
    registry.load(state.nodes);
  }

  return {
    registry, init, remaining, registerNode, learn, unlearn, nodeStatus,
    missingRanks, snapshot, restore, isReady: () => initialized,
    get budget() { return budget; },
  };
}

module.exports = {
  createEngine, E_RANGE, E_STATE, E_DUP, E_NOT_FOUND,
  E_PREREQ, E_BUDGET, E_RANK, E_DEPENDENT,
};

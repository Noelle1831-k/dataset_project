"use strict";

const MAX_AGENTS = 128;

class CapacityError extends Error {
  constructor() {
    super("CAPACITY");
    this.code = "CAPACITY";
  }
}

function createRegistry() {
  const agents = new Map();
  const order = [];

  function size() {
    return agents.size;
  }

  function contains(agentId) {
    return agents.has(agentId);
  }

  function get(agentId) {
    return agents.get(agentId);
  }

  function add(agent) {
    if (agents.has(agent.id)) return false;
    if (agents.size >= MAX_AGENTS) throw new CapacityError();
    agents.set(agent.id, agent);
    order.push(agent.id);
    return true;
  }

  function values() {
    return order.filter((id) => agents.has(id)).map((id) => agents.get(id));
  }

  function snapshot() {
    return values().map((agent) => ({ ...agent }));
  }

  function restore(saved) {
    agents.clear();
    order.length = 0;
    for (const source of saved) {
      const agent = { ...source };
      agents.set(agent.id, agent);
      order.push(agent.id);
    }
  }

  function statusCounts() {
    const counts = { active: 0, alert: 0, critical: 0 };
    for (const agent of values()) counts[agent.status] += 1;
    return counts;
  }

  return { size, contains, get, add, values, snapshot, restore, statusCounts };
}

module.exports = { createRegistry, CapacityError, MAX_AGENTS };

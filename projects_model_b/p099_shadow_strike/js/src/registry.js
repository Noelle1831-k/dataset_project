"use strict";

const domain = require("./domain");

class RegistryError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createRegistry() {
  const agents = new Map();
  const targets = new Map();
  return {
    addAgent(agent) {
      if (agents.has(agent.agentId)) {
        throw new RegistryError("DUPLICATE");
      }
      if (agents.size >= domain.MAX_AGENTS) {
        throw new RegistryError("LIMIT");
      }
      agents.set(agent.agentId, agent);
      return agent;
    },
    addTarget(target) {
      if (targets.has(target.targetId)) {
        throw new RegistryError("DUPLICATE");
      }
      if (targets.size >= domain.MAX_TARGETS) {
        throw new RegistryError("LIMIT");
      }
      targets.set(target.targetId, target);
      return target;
    },
    getAgent(agentId) {
      const agent = agents.get(agentId);
      if (agent === undefined) {
        throw new RegistryError("NOT_FOUND");
      }
      return agent;
    },
    getTarget(targetId) {
      const target = targets.get(targetId);
      if (target === undefined) {
        throw new RegistryError("NOT_FOUND");
      }
      return target;
    },
    removeAgent(agentId) {
      return agents.delete(agentId);
    },
    removeTarget(targetId) {
      return targets.delete(targetId);
    },
    agentCount() {
      return agents.size;
    },
    targetCount() {
      return targets.size;
    },
    agentList() {
      return Array.from(agents.values());
    },
    targetList() {
      return Array.from(targets.values());
    },
    activeTargets() {
      let total = 0;
      for (const target of targets.values()) {
        if (target.active) {
          total += 1;
        }
      }
      return total;
    },
    eliminatedTargets() {
      let total = 0;
      for (const target of targets.values()) {
        if (!target.active) {
          total += 1;
        }
      }
      return total;
    },
    totalScore() {
      let total = 0;
      for (const agent of agents.values()) {
        total += agent.score;
      }
      return total;
    },
  };
}

module.exports = { RegistryError, createRegistry };

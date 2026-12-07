"use strict";

const domain = require("./domain");
const { createJournal } = require("./journal");
const { ensureKeys, requireId, requireInt } = require("./lexer");
const { RegistryError, createRegistry } = require("./registry");

class OperationError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createEngine() {
  let mission = null;
  let registry = createRegistry();
  let journal = createJournal();

  function requireMission() {
    if (mission === null) {
      throw new OperationError("STATE");
    }
    return mission;
  }

  return {
    getMission() {
      return mission;
    },
    getRegistry() {
      return registry;
    },
    initialize(pairs) {
      ensureKeys(pairs, ["mission", "security", "alert_limit", "turn_limit"]);
      const missionId = requireId(pairs, "mission");
      const security = requireInt(pairs, "security", 1, 1000);
      const alertLimit = requireInt(pairs, "alert_limit", 1, 1000);
      const turnLimit = requireInt(pairs, "turn_limit", 1, 200);
      mission = domain.createMission(missionId, security, alertLimit, turnLimit);
      registry = createRegistry();
      journal = createJournal();
      return mission;
    },
    deploy(pairs) {
      requireMission();
      const hasAgent = Object.prototype.hasOwnProperty.call(pairs, "agent");
      const hasTarget = Object.prototype.hasOwnProperty.call(pairs, "target");
      if (hasAgent === hasTarget) {
        throw new OperationError("ARG");
      }
      if (hasAgent) {
        ensureKeys(pairs, ["agent", "stealth", "skill"]);
        const agentId = requireId(pairs, "agent");
        const stealth = requireInt(pairs, "stealth", 0, 1000);
        const skill = requireInt(pairs, "skill", 0, 1000);
        const agent = domain.createAgent(agentId, stealth, skill);
        try {
          registry.addAgent(agent);
        } catch (error) {
          if (error instanceof RegistryError) {
            throw new OperationError(error.code);
          }
          throw error;
        }
        journal.recordDeploy("agent", agentId);
        return { kind: "agent", entity: agent };
      }
      ensureKeys(pairs, ["target", "guard", "value"]);
      const targetId = requireId(pairs, "target");
      const guard = requireInt(pairs, "guard", 0, 1000);
      const value = requireInt(pairs, "value", 1, 1000);
      const target = domain.createTarget(targetId, guard, value);
      try {
        registry.addTarget(target);
      } catch (error) {
        if (error instanceof RegistryError) {
          throw new OperationError(error.code);
        }
        throw error;
      }
      journal.recordDeploy("target", targetId);
      return { kind: "target", entity: target };
    },
    strike(pairs) {
      const current = requireMission();
      ensureKeys(pairs, ["agent", "target"]);
      const agentId = requireId(pairs, "agent");
      const targetId = requireId(pairs, "target");
      if (current.status !== domain.ACTIVE) {
        throw new OperationError("STATE");
      }
      let agent;
      let target;
      try {
        agent = registry.getAgent(agentId);
        target = registry.getTarget(targetId);
      } catch (error) {
        if (error instanceof RegistryError) {
          throw new OperationError(error.code);
        }
        throw error;
      }
      if (!target.active) {
        throw new OperationError("STATE");
      }
      const success = domain.isSuccess(agent, target, current);
      const silent = success ? domain.isSilent(agent, target, current) : false;
      const points = success ? domain.pointsFor(target, silent) : 0;
      const exposure = domain.exposureFor(agent, target, current);
      const old = {
        score: agent.score,
        strikes: agent.strikes,
        detections: agent.detections,
        targetActive: target.active,
        alert: current.alert,
        turn: current.turn,
        status: current.status,
        silentHits: current.silentHits,
      };
      if (success) {
        target.active = false;
        agent.strikes += 1;
        agent.score += points;
        if (silent) {
          current.silentHits += 1;
        }
      } else {
        agent.detections += 1;
      }
      current.alert += exposure;
      current.turn += 1;
      current.status = domain.resolveStatus(current, registry.activeTargets());
      journal.recordStrike(
        agentId,
        targetId,
        old.score,
        old.strikes,
        old.detections,
        old.targetActive,
        old.alert,
        old.turn,
        old.status,
        old.silentHits
      );
      return {
        agent: agentId,
        target: targetId,
        result: success ? "hit" : "miss",
        silent: silent ? 1 : 0,
        points,
        alert: current.alert,
        turn: current.turn,
        status: current.status,
      };
    },
    rollback(steps) {
      const current = requireMission();
      const reverted = journal.rollback(steps, registry, current);
      return { reverted, mission: current };
    },
  };
}

module.exports = { OperationError, createEngine };

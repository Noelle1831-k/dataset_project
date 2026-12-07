"use strict";

const {
  ROLE_MULTIPLIER,
  TARGETS,
  applyThreat,
  buildAgent,
  statusForThreat,
} = require("./domain");
const {
  LexError,
  readChoice,
  readInt,
  readToken,
  requireKeys,
} = require("./lexer");
const { CapacityError } = require("./registry");

class OperationError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createEngine(repository, journal) {
  const ammoCeiling = 9999;
  const medkitCeiling = 999;

  function capture() {
    if (!journal.capture(repository.snapshot())) throw new OperationError("CAPACITY");
  }

  function initAgent(args) {
    requireKeys(
      args,
      ["id", "call", "role", "zone", "threat", "ammo", "medkits"],
      ["id", "call", "role", "zone", "threat", "ammo", "medkits"],
    );
    const agentId = readInt(args, "id", 1, 999999);
    const call = readToken(args, "call", true, true, false);
    const role = readChoice(args, "role", ["assault", "recon", "support", "heavy"]);
    const zone = readToken(args, "zone", true, false, true);
    const threat = readInt(args, "threat", 0, 100);
    const ammo = readInt(args, "ammo", 0, 9999);
    const medkits = readInt(args, "medkits", 0, 999);
    if (repository.contains(agentId)) throw new OperationError("DUPLICATE");
    capture();
    try {
      repository.add(buildAgent(agentId, call, role, zone, threat, ammo, medkits));
    } catch (error) {
      if (error instanceof CapacityError) throw new OperationError("CAPACITY");
      throw error;
    }
    return `OK INIT id=${agentId} status=${statusForThreat(threat)} score=0`;
  }

  function engage(args) {
    requireKeys(args, ["id", "target", "shots", "power"], ["id", "target", "shots", "power"]);
    const agentId = readInt(args, "id", 1, 999999);
    const target = readChoice(args, "target", ["grunt", "elite", "boss"]);
    const shots = readInt(args, "shots", 1, 100);
    const power = readInt(args, "power", 1, 5);
    const agent = repository.get(agentId);
    if (agent === undefined) throw new OperationError("NOT_FOUND");
    if (agent.ammo < shots) throw new OperationError("NO_AMMO");
    const damage = shots * power * ROLE_MULTIPLIER[agent.role];
    const hp = TARGETS[target].hp;
    capture();
    agent.ammo -= shots;
    agent.shots += shots;
    agent.engagements += 1;
    const killed = damage >= hp ? 1 : 0;
    if (killed) {
      agent.kills += 1;
      agent.score += hp * 10 + shots * power;
      applyThreat(agent, TARGETS[target].threatDrop);
    } else {
      agent.score += Math.max(1, Math.floor(damage / 2));
    }
    return `OK ENGAGE id=${agentId} target=${target} kill=${killed} damage=${damage} ` +
      `score=${agent.score} threat=${agent.threat} ammo=${agent.ammo}`;
  }

  function resupply(args) {
    requireKeys(args, ["id", "ammo", "medkits"], ["id", "ammo", "medkits"]);
    const agentId = readInt(args, "id", 1, 999999);
    const ammoAdd = readInt(args, "ammo", 0, 500);
    const medkitAdd = readInt(args, "medkits", 0, 50);
    if (ammoAdd === 0 && medkitAdd === 0) throw new LexError("BAD_ARG");
    const agent = repository.get(agentId);
    if (agent === undefined) throw new OperationError("NOT_FOUND");
    capture();
    agent.ammo = Math.min(ammoCeiling, agent.ammo + ammoAdd);
    agent.medkits = Math.min(medkitCeiling, agent.medkits + medkitAdd);
    return `OK RESUPPLY id=${agentId} ammo=${agent.ammo} medkits=${agent.medkits} ` +
      `status=${agent.status}`;
  }

  return { initAgent, engage, resupply };
}

module.exports = { createEngine, OperationError };

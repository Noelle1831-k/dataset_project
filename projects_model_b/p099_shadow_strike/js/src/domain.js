"use strict";

const ACTIVE = "active";
const FAILED = "failed";
const COMPLETED = "completed";
const ELIMINATED = "eliminated";
const MAX_AGENTS = 128;
const MAX_TARGETS = 128;

function createMission(missionId, security, alertLimit, turnLimit) {
  return {
    missionId,
    security,
    alertLimit,
    turnLimit,
    alert: 0,
    turn: 0,
    silentHits: 0,
    status: ACTIVE,
  };
}

function createAgent(agentId, stealth, skill) {
  return {
    agentId,
    stealth,
    skill,
    strikes: 0,
    detections: 0,
    score: 0,
  };
}

function createTarget(targetId, guard, value) {
  return { targetId, guard, value, active: true };
}

function attackRating(agent) {
  return agent.skill * 3 + agent.stealth + 100;
}

function defenseRating(target, mission) {
  return target.guard * 2 + mission.security;
}

function isSuccess(agent, target, mission) {
  return attackRating(agent) >= defenseRating(target, mission);
}

function isSilent(agent, target, mission) {
  return attackRating(agent) >= defenseRating(target, mission) + 250;
}

function exposureFor(agent, target, mission) {
  if (!isSuccess(agent, target, mission)) {
    return 300;
  }
  if (isSilent(agent, target, mission)) {
    return Math.max(0, 80 - Math.floor(agent.stealth / 20));
  }
  return 180;
}

function pointsFor(target, silent) {
  return target.value * 100 + (silent ? 300 : 100);
}

function resolveStatus(mission, activeTargets) {
  if (mission.alert > mission.alertLimit || mission.turn > mission.turnLimit) {
    return FAILED;
  }
  if (activeTargets === 0) {
    return COMPLETED;
  }
  return ACTIVE;
}

module.exports = {
  ACTIVE,
  FAILED,
  COMPLETED,
  ELIMINATED,
  MAX_AGENTS,
  MAX_TARGETS,
  createMission,
  createAgent,
  createTarget,
  attackRating,
  defenseRating,
  isSuccess,
  isSilent,
  exposureFor,
  pointsFor,
  resolveStatus,
};

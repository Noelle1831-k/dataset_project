"use strict";

const MAX_MEMBERS = 64;
const MAX_QUESTS = 64;
const MAX_TEAM = 6;
const MAX_HISTORY = 32;
const OPEN = "OPEN";
const DONE = "DONE";
const OVERDUE = "OVERDUE";
const ROLES = ["TANK", "HEAL", "DPS", "SCOUT"];

class State {
  constructor() {
    this.reset();
  }

  reset() {
    this.tick = 0;
    this.alerts = 0;
    this.members = new Map();
    this.quests = new Map();
  }

  snapshot() {
    const members = new Map();
    for (const [id, member] of this.members) {
      members.set(id, Object.assign({}, member));
    }
    const quests = new Map();
    for (const [id, quest] of this.quests) {
      const copy = Object.assign({}, quest);
      copy.team = quest.team.slice();
      quests.set(id, copy);
    }
    return {
      tick: this.tick,
      alerts: this.alerts,
      members,
      quests
    };
  }

  restore(snap) {
    this.tick = snap.tick;
    this.alerts = snap.alerts;
    this.members = new Map();
    for (const [id, member] of snap.members) {
      this.members.set(id, Object.assign({}, member));
    }
    this.quests = new Map();
    for (const [id, quest] of snap.quests) {
      const copy = Object.assign({}, quest);
      copy.team = quest.team.slice();
      this.quests.set(id, copy);
    }
  }
}

function questIds(state) {
  return Array.from(state.quests.keys()).sort((a, b) => a - b);
}

function memberIds(state) {
  return Array.from(state.members.keys()).sort((a, b) => a - b);
}

function teamPower(state, quest) {
  let total = 0;
  for (const mid of quest.team) {
    const member = state.members.get(mid);
    if (member !== undefined) {
      total += member.power;
    }
  }
  return total;
}

function roleCoverage(state, quest) {
  const seen = new Set();
  for (const mid of quest.team) {
    const member = state.members.get(mid);
    if (member !== undefined) {
      seen.add(member.role);
    }
  }
  return seen.size;
}

function releaseTeam(state, quest) {
  for (const mid of quest.team) {
    const member = state.members.get(mid);
    if (member !== undefined) {
      member.quest = 0;
    }
  }
}

module.exports = {
  MAX_MEMBERS,
  MAX_QUESTS,
  MAX_TEAM,
  MAX_HISTORY,
  OPEN,
  DONE,
  OVERDUE,
  ROLES,
  State,
  questIds,
  memberIds,
  teamPower,
  roleCoverage,
  releaseTeam
};

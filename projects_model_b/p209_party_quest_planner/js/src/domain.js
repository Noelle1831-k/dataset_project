"use strict";

const ROLES = ["tank", "healer", "dps", "support"];
const STATUSES = ["open", "active", "done"];
const STATUS_ORDER = { active: 0, open: 1, done: 2 };

function createState() {
  return {
    initialized: false,
    party: "",
    capacity: 0,
    tick: 0,
    nextSlot: 1,
    members: {},
    quests: {},
  };
}

function buildMember(memberId, name, role, slot) {
  return {
    memberId,
    name,
    role,
    slot,
    points: 0,
    completed: 0,
  };
}

function buildQuest(questId, title, difficulty, reward) {
  return {
    questId,
    title,
    difficulty,
    reward,
    required: difficulty * 100,
    progress: 0,
    status: "open",
    team: [],
  };
}

function questPct(quest) {
  if (quest.required <= 0) {
    return 0;
  }
  const value = Math.floor((quest.progress * 10000) / quest.required);
  return Math.max(0, Math.min(10000, value));
}

function cloneState(state) {
  const members = {};
  for (const key of Object.keys(state.members)) {
    const item = state.members[key];
    members[key] = {
      memberId: item.memberId,
      name: item.name,
      role: item.role,
      slot: item.slot,
      points: item.points,
      completed: item.completed,
    };
  }
  const quests = {};
  for (const key of Object.keys(state.quests)) {
    const item = state.quests[key];
    quests[key] = {
      questId: item.questId,
      title: item.title,
      difficulty: item.difficulty,
      reward: item.reward,
      required: item.required,
      progress: item.progress,
      status: item.status,
      team: item.team.slice(),
    };
  }
  return {
    initialized: state.initialized,
    party: state.party,
    capacity: state.capacity,
    tick: state.tick,
    nextSlot: state.nextSlot,
    members,
    quests,
  };
}

function statusRank(status) {
  if (Object.prototype.hasOwnProperty.call(STATUS_ORDER, status)) {
    return STATUS_ORDER[status];
  }
  return 99;
}

module.exports = {
  ROLES,
  STATUSES,
  STATUS_ORDER,
  createState,
  buildMember,
  buildQuest,
  questPct,
  cloneState,
  statusRank,
};

"use strict";

const { ROLES, STATUS_ORDER, questPct } = require("./domain");

function createRegistry(initialState) {
  let state = initialState;

  function bind(nextState) {
    state = nextState;
    return registry;
  }

  function member(memberId) {
    if (Object.prototype.hasOwnProperty.call(state.members, memberId)) {
      return state.members[memberId];
    }
    return null;
  }

  function quest(questId) {
    if (Object.prototype.hasOwnProperty.call(state.quests, questId)) {
      return state.quests[questId];
    }
    return null;
  }

  function addMember(item) {
    state.members[item.memberId] = item;
    state.nextSlot = item.slot + 1;
  }

  function addQuest(item) {
    state.quests[item.questId] = item;
  }

  function roleCounts() {
    const counts = {};
    for (let i = 0; i < ROLES.length; i += 1) {
      counts[ROLES[i]] = 0;
    }
    for (const item of Object.values(state.members)) {
      counts[item.role] = (counts[item.role] || 0) + 1;
    }
    return counts;
  }

  function memberActive(memberId) {
    let total = 0;
    for (const item of Object.values(state.quests)) {
      if (item.status === "active" && item.team.includes(memberId)) {
        total += 1;
      }
    }
    return total;
  }

  function statusCounts() {
    const counts = { open: 0, active: 0, done: 0 };
    for (const item of Object.values(state.quests)) {
      counts[item.status] = (counts[item.status] || 0) + 1;
    }
    return counts;
  }

  function memberRows() {
    const rows = [];
    for (const item of Object.values(state.members)) {
      rows.push({
        id: item.memberId,
        name: item.name,
        role: item.role,
        slot: item.slot,
        points: item.points,
        completed: item.completed,
        active: memberActive(item.memberId),
      });
    }
    return rows;
  }

  function questRows() {
    const rows = [];
    for (const item of Object.values(state.quests)) {
      rows.push({
        id: item.questId,
        title: item.title,
        difficulty: item.difficulty,
        reward: item.reward,
        required: item.required,
        progress: item.progress,
        pct: questPct(item),
        status: item.status,
        team: item.team.slice(),
        rank: STATUS_ORDER[item.status] === undefined ? 99 : STATUS_ORDER[item.status],
      });
    }
    return rows;
  }

  const registry = {
    bind,
    member,
    quest,
    addMember,
    addQuest,
    roleCounts,
    memberActive,
    statusCounts,
    memberRows,
    questRows,
  };
  return registry;
}

module.exports = { createRegistry };

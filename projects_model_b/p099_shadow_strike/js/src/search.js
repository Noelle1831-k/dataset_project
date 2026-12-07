"use strict";

const AGENT_SORTS = new Set(["id", "score", "skill", "stealth", "strikes"]);
const TARGET_SORTS = new Set(["id", "guard", "value", "status"]);
const STATUSES = new Set(["all", "active", "eliminated"]);

class SearchError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function agentOrder(left, right, sortKey) {
  if (sortKey === "id") {
    return compareIds(left.agentId, right.agentId);
  }
  let delta = 0;
  if (sortKey === "score") {
    delta = right.score - left.score;
  } else if (sortKey === "skill") {
    delta = right.skill - left.skill;
  } else if (sortKey === "stealth") {
    delta = right.stealth - left.stealth;
  } else {
    delta = right.strikes - left.strikes;
  }
  if (delta !== 0) {
    return delta;
  }
  return compareIds(left.agentId, right.agentId);
}

function filterAgents(registry, status, sortKey, limit) {
  if (!STATUSES.has(status) || !AGENT_SORTS.has(sortKey)) {
    throw new SearchError("ARG");
  }
  const rows = status === "eliminated" ? [] : registry.agentList();
  rows.sort((left, right) => agentOrder(left, right, sortKey));
  return rows.slice(0, limit);
}

function targetOrder(left, right, sortKey) {
  if (sortKey === "id") {
    return compareIds(left.targetId, right.targetId);
  }
  let delta = 0;
  if (sortKey === "guard") {
    delta = right.guard - left.guard;
  } else if (sortKey === "value") {
    delta = right.value - left.value;
  } else {
    delta = (left.active ? 0 : 1) - (right.active ? 0 : 1);
  }
  if (delta !== 0) {
    return delta;
  }
  return compareIds(left.targetId, right.targetId);
}

function filterTargets(registry, status, sortKey, limit) {
  if (!STATUSES.has(status) || !TARGET_SORTS.has(sortKey)) {
    throw new SearchError("ARG");
  }
  const rows = registry.targetList().filter((target) => {
    if (status === "active") {
      return target.active;
    }
    if (status === "eliminated") {
      return !target.active;
    }
    return true;
  });
  rows.sort((left, right) => targetOrder(left, right, sortKey));
  return rows.slice(0, limit);
}

function leaderboard(registry, limit) {
  const rows = registry.agentList();
  rows.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.strikes !== right.strikes) {
      return right.strikes - left.strikes;
    }
    return compareIds(left.agentId, right.agentId);
  });
  return rows.slice(0, limit);
}

module.exports = {
  SearchError,
  compareIds,
  filterAgents,
  filterTargets,
  leaderboard,
};

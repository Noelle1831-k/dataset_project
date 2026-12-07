"use strict";

const {
  EXERCISES, goalRank, validateEquipment, validateGoal, validateLevel,
} = require("./domain");
const { InputError, decodeInt } = require("./lexer");
const { compareIds } = require("./ops");

function filterCatalog(goalToken, levelToken, equipToken) {
  const goal = validateGoal(goalToken);
  const level = validateLevel(decodeInt(levelToken, "level"));
  const equipment = validateEquipment(decodeInt(equipToken, "equip"));
  const matches = [];
  for (const item of EXERCISES) {
    if (!item.goals.includes(goal)) {
      continue;
    }
    if ((item.equipment & equipment) !== item.equipment) {
      continue;
    }
    if (item.intensity > level) {
      continue;
    }
    const score = item.intensity * 10 + (7 - goalRank(goal, item.muscle)) * 4;
    matches.push({ sortScore: -score, exId: item.exId });
  }
  matches.sort((left, right) => left.sortScore - right.sortScore || compareIds(left.exId, right.exId));
  if (matches.length === 0) {
    return ["FILTER 0"];
  }
  const ids = matches.map((match) => match.exId).join(",");
  return ["FILTER " + String(matches.length) + " " + ids];
}

function leaderboard(registry, countToken) {
  const limit = decodeInt(countToken, "k", 1, 20);
  if (registry.count() === 0) {
    throw new InputError("EMPTY", "users");
  }
  const users = Array.from(registry.users.values());
  users.sort((left, right) => {
    if (left.totalLoad !== right.totalLoad) {
      return right.totalLoad - left.totalLoad;
    }
    if (left.sessions !== right.sessions) {
      return right.sessions - left.sessions;
    }
    return compareIds(left.uid, right.uid);
  });
  const shown = users.slice(0, limit);
  const lines = ["LEADERBOARD " + String(shown.length)];
  shown.forEach((user, index) => {
    lines.push("RANK " + String(index + 1) + " " + user.uid + " " + String(user.totalLoad) + " " + String(user.sessions));
  });
  return lines;
}

module.exports = { filterCatalog, leaderboard };

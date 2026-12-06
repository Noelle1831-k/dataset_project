"use strict";

const { isIdent, skillIndex, skillName } = require("./parser");
const { avgOf, globalStatsLine, skillLine, userLine } = require("./analytics");

function querySkill(state, skill) {
  let attempts = 0;
  let points = 0;
  let scoreSum = 0;
  for (let i = 0; i < state.users.length; i++) {
    const slot = state.users[i].skills[skill];
    attempts += slot.attempts;
    points += slot.points;
    scoreSum += slot.scoreSum;
  }
  return skillLine(skillName(skill), attempts, points, scoreSum);
}

function queryUser(state, uid) {
  const user = state.findUser(uid);
  if (user === null) {
    return ["ERR UNKNOWN_USER"];
  }
  return [userLine(user)];
}

function queryCommand(state, args) {
  if (args.length === 1) {
    if (args[0] === "STATS") {
      return [globalStatsLine(state)];
    }
    return ["ERR ARGS"];
  }
  if (args.length === 2) {
    if (args[0] === "SKILL") {
      const skill = skillIndex(args[1]);
      if (skill < 0) {
        return ["ERR SKILL"];
      }
      return [querySkill(state, skill)];
    }
    if (args[0] === "USER") {
      if (!isIdent(args[1])) {
        return ["ERR ID"];
      }
      return queryUser(state, args[1]);
    }
  }
  return ["ERR ARGS"];
}

function scanUsers(state, minPoints) {
  const found = [];
  for (let i = 0; i < state.users.length; i++) {
    const user = state.users[i];
    if (user.points >= minPoints && user.attempts > 0) {
      found.push(user.uid);
    }
  }
  return found;
}

module.exports = { avgOf, querySkill, queryUser, queryCommand, scanUsers };

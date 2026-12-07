"use strict";

const { isRole, parseBounded } = require("./parser");
const { findAthlete } = require("./store");

function athleteLine(athlete) {
  return `ATHLETE ${athlete.id} ${athlete.name} ${athlete.role} ` +
    `${athlete.cost} ${athlete.skill} ${athlete.matches}`;
}

function listLines(state, args) {
  if (args.length > 1) {
    return ["ERR SYNTAX"];
  }
  let role = null;
  if (args.length === 1) {
    if (!isRole(args[0])) {
      return ["ERR ROLE"];
    }
    role = args[0];
  }
  const ordered = state.roster.slice().sort((left, right) => left.id - right.id);
  const lines = [];
  let shown = 0;
  for (const athlete of ordered) {
    if (role !== null && athlete.role !== role) {
      continue;
    }
    lines.push(athleteLine(athlete));
    shown += 1;
  }
  lines.push(`END ${shown}`);
  return lines;
}

function showLines(state, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const aid = parseBounded(args[0], 1, 9999);
  if (aid === null) {
    return ["ERR RANGE"];
  }
  const athlete = findAthlete(state, aid);
  if (athlete === null) {
    return ["ERR NO_ID"];
  }
  return [athleteLine(athlete)];
}

function roleCounts(state) {
  const counts = { FWD: 0, MID: 0, DEF: 0, GK: 0 };
  for (const athlete of state.roster) {
    if (Object.prototype.hasOwnProperty.call(counts, athlete.role)) {
      counts[athlete.role] += 1;
    }
  }
  return counts;
}

module.exports = { athleteLine, listLines, showLines, roleCounts };

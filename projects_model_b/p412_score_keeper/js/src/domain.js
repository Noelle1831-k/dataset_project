"use strict";

const { isTeamToken } = require("./lexer");

const MAX_TEAMS = 64;
const MAX_SCORE = 1000000;
const MAX_TICKS = 1000000;
const MAX_DELTA = 1000;
const MAX_TICK_STEP = 1000;
const MAX_STEPS = 100;
const MAX_JOURNAL = 1024;
const STATUS_ACTIVE = "ACTIVE";

function createTeam(teamId) {
  if (!isTeamToken(teamId)) {
    return null;
  }
  return {
    team: teamId,
    score: 0,
    ticks: 0,
    updates: 0,
    status: STATUS_ACTIVE,
  };
}

function applyUpdate(team, delta, ticks) {
  if (delta < -MAX_DELTA || delta > MAX_DELTA) {
    return "DOMAIN";
  }
  if (ticks < 0 || ticks > MAX_TICK_STEP) {
    return "DOMAIN";
  }
  const nextScore = team.score + delta;
  const nextTicks = team.ticks + ticks;
  if (nextScore < 0 || nextScore > MAX_SCORE) {
    return "DOMAIN";
  }
  if (nextTicks < 0 || nextTicks > MAX_TICKS) {
    return "DOMAIN";
  }
  team.score = nextScore;
  team.ticks = nextTicks;
  team.updates += 1;
  return null;
}

module.exports = {
  MAX_TEAMS,
  MAX_SCORE,
  MAX_TICKS,
  MAX_DELTA,
  MAX_TICK_STEP,
  MAX_STEPS,
  MAX_JOURNAL,
  STATUS_ACTIVE,
  createTeam,
  applyUpdate,
};

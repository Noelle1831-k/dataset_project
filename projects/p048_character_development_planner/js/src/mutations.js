"use strict";

const { parse_int, parse_name } = require("./parser");
const { MAX_SKILLS, MAX_RANK, Skill } = require("./store");

function cmd_init(state, history, args) {
  if (args.length !== 3) {
    return "ERR ARGS";
  }
  const level = parse_int(args[0], 1, 100);
  const xp = parse_int(args[1], 0, 1000000000);
  const points = parse_int(args[2], 0, 1000000000);
  if (level === null || xp === null || points === null) {
    return "ERR ARG";
  }
  state.reset(level, xp, points);
  history.clear();
  return "OK INIT " + level + " " + xp + " " + points;
}

function cmd_add(state, history, args) {
  if (args.length !== 6) {
    return "ERR ARGS";
  }
  const skillId = parse_int(args[0], 1, 1000000);
  const name = parse_name(args[1]);
  const cost = parse_int(args[2], 1, 100000);
  const power = parse_int(args[3], 0, 100000);
  const tier = parse_int(args[4], 1, 5);
  const reqLevel = parse_int(args[5], 1, 100);
  if (skillId === null || cost === null || power === null) {
    return "ERR ARG";
  }
  if (tier === null || reqLevel === null) {
    return "ERR ARG";
  }
  if (name === null) {
    return "ERR NAME";
  }
  if (state.find(skillId) !== undefined) {
    return "ERR DUP";
  }
  if (state.skills.length >= MAX_SKILLS) {
    return "ERR FULL";
  }
  history.record(state, "ADD");
  state.add(new Skill(skillId, name, cost, power, tier, reqLevel));
  return "OK ADD " + skillId;
}

function cmd_plan(state, history, args) {
  if (args.length !== 2) {
    return "ERR ARGS";
  }
  const skillId = parse_int(args[0], 1, 1000000);
  const target = parse_int(args[1], 0, MAX_RANK);
  if (skillId === null || target === null) {
    return "ERR ARG";
  }
  const skill = state.find(skillId);
  if (skill === undefined) {
    return "ERR ID";
  }
  if (target === skill.rank) {
    return "OK PLAN " + skillId + " " + target + " " + state.skillPoints;
  }
  if (target > skill.rank) {
    if (state.level < skill.reqLevel) {
      return "ERR LEVEL";
    }
    const charge = (target - skill.rank) * skill.cost;
    if (charge > state.skillPoints) {
      return "ERR POINTS";
    }
    history.record(state, "PLAN");
    state.skillPoints -= charge;
  } else {
    const refund = (skill.rank - target) * skill.cost;
    history.record(state, "PLAN");
    state.skillPoints += refund;
  }
  skill.rank = target;
  return "OK PLAN " + skillId + " " + target + " " + state.skillPoints;
}

module.exports = { cmd_init, cmd_add, cmd_plan };

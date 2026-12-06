"use strict";

const { parse_int } = require("./parser");

function matches(skill, tier, maxCost) {
  if (tier !== 0 && skill.tier !== tier) {
    return false;
  }
  return skill.cost <= maxCost;
}

function filter_skills(state, tier, maxCost) {
  const result = state.skills.filter((skill) => matches(skill, tier, maxCost));
  result.sort((left, right) => left.skillId - right.skillId);
  return result;
}

function cmd_list(state, args) {
  if (args.length !== 2) {
    return "ERR ARGS";
  }
  const tier = parse_int(args[0], 0, 5);
  const maxCost = parse_int(args[1], 0, 100000);
  if (tier === null || maxCost === null) {
    return "ERR ARG";
  }
  const rows = filter_skills(state, tier, maxCost);
  const lines = ["LIST " + rows.length];
  for (const skill of rows) {
    lines.push("SKILL " + skill.skillId + " " + skill.name + " " +
      skill.rank + " " + skill.cost + " " + skill.power + " " +
      skill.tier + " " + skill.reqLevel + " " + skill.score());
  }
  return lines.join("\n");
}

module.exports = { matches, filter_skills, cmd_list };

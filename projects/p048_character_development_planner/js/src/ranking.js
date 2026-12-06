"use strict";

const { parse_int } = require("./parser");

function skill_score(skill) {
  if (skill.rank <= 0) {
    return 0;
  }
  return skill.power * skill.rank + (skill.tier - 1) * 10 * skill.rank;
}

function top_skills(state, limit) {
  const learned = state.learned();
  learned.sort((left, right) => {
    const delta = skill_score(right) - skill_score(left);
    if (delta !== 0) {
      return delta;
    }
    return left.skillId - right.skillId;
  });
  return learned.slice(0, limit);
}

function cmd_top(state, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const limit = parse_int(args[0], 0, 200);
  if (limit === null) {
    return "ERR ARG";
  }
  const rows = top_skills(state, limit);
  const lines = ["TOP " + rows.length];
  for (let pos = 0; pos < rows.length; pos += 1) {
    const skill = rows[pos];
    lines.push("RANK " + (pos + 1) + " " + skill.skillId + " " +
      skill.name + " " + skill.rank + " " + skill_score(skill));
  }
  return lines.join("\n");
}

module.exports = { skill_score, top_skills, cmd_top };

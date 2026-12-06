"use strict";

const { ROLES } = require("./parser");
const { leader } = require("./ranking");

function roleSummary(state) {
  const lines = [];
  for (const role of ROLES) {
    let count = 0;
    let total = 0;
    for (const player of state.players.values()) {
      if (player.role === role) {
        count += 1;
        total += player.rating;
      }
    }
    const average = count > 0 ? Math.floor(total / count) : 0;
    lines.push(`ROLE ${role} count=${count} avg=${average}`);
  }
  return lines;
}

function buildStats(state) {
  const lines = [
    `STATS teams=${state.teams.size} players=${state.players.size} ` +
    `budget=${state.budget} wage_bill=${state.wageBill} cap=${state.wageCap} ` +
    `matches=${state.matches} goals=${state.goals} revenue=${state.revenue}`
  ];
  const top = leader(state);
  if (top === null) {
    lines.push("LEADER team=0 name=NONE points=0 gd=0");
  } else {
    lines.push(`LEADER team=${top.teamId} name=${top.name} points=${top.points} gd=${top.goalDiff()}`);
  }
  for (const line of roleSummary(state)) {
    lines.push(line);
  }
  return lines;
}

module.exports = { roleSummary, buildStats };

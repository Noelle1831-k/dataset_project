"use strict";

const { teamPoints, teamPower } = require("./store");

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function compareRows(left, right) {
  if (left.points !== right.points) {
    return right.points - left.points;
  }
  if (left.team.wins !== right.team.wins) {
    return right.team.wins - left.team.wins;
  }
  if (left.power !== right.power) {
    return right.power - left.power;
  }
  return compareIds(left.team.id, right.team.id);
}

function rankingRows(state, sport, limit) {
  const candidates = [];
  for (const team of state.teams) {
    if (sport !== "ALL" && team.sport !== sport) {
      continue;
    }
    candidates.push({
      team: team,
      points: teamPoints(team),
      power: teamPower(state, team),
    });
  }
  candidates.sort(compareRows);
  const selected = [];
  let index = 0;
  while (index < candidates.length && index < limit) {
    const row = candidates[index];
    selected.push({
      position: index + 1,
      team: row.team,
      points: row.points,
      power: row.power,
    });
    index += 1;
  }
  return selected;
}

module.exports = { compareIds, rankingRows };

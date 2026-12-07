"use strict";

const { rosterCount, totalSkill, totalSpent } = require("./store");

function matchSummary(state) {
  let wins = 0;
  let draws = 0;
  let losses = 0;
  let points = 0;
  for (const entry of state.matches) {
    const result = entry[5];
    if (result === "WIN") {
      wins += 1;
    } else if (result === "DRAW") {
      draws += 1;
    } else {
      losses += 1;
    }
    points += entry[6];
  }
  return { wins: wins, draws: draws, losses: losses, points: points };
}

function medianSkill(state) {
  const values = state.roster.map((athlete) => athlete.skill).sort((a, b) => a - b);
  const size = values.length;
  if (size === 0) {
    return 0;
  }
  const mid = Math.floor(size / 2);
  if (size % 2 === 1) {
    return values[mid];
  }
  return Math.floor((values[mid - 1] + values[mid]) / 2);
}

function peakSkill(state) {
  if (state.roster.length === 0) {
    return 0;
  }
  let best = state.roster[0].skill;
  for (let index = 1; index < state.roster.length; index += 1) {
    if (state.roster[index].skill > best) {
      best = state.roster[index].skill;
    }
  }
  return best;
}

function statsLine(state) {
  const count = rosterCount(state);
  let mean = 0;
  if (count > 0) {
    mean = Math.floor(totalSkill(state) / count);
  }
  const summary = matchSummary(state);
  return (
    `STATS budget=${state.budget} tick=${state.tick} roster=${count} ` +
    `wins=${summary.wins} draws=${summary.draws} losses=${summary.losses} ` +
    `points=${summary.points} mean_skill=${mean} median_skill=${medianSkill(state)} ` +
    `top_skill=${peakSkill(state)} spent=${totalSpent(state)}`
  );
}

module.exports = { matchSummary, medianSkill, peakSkill, statsLine };

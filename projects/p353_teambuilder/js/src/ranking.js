"use strict";

const { ROLE_WEIGHT } = require("./parser");
const { CAPACITY } = require("./store");

function groupMean(state, roles) {
  let total = 0;
  let weight = 0;
  for (const athlete of state.roster) {
    if (roles.indexOf(athlete.role) !== -1) {
      const w = ROLE_WEIGHT[athlete.role];
      total += athlete.skill * w;
      weight += w;
    }
  }
  if (weight === 0) {
    return 0;
  }
  return Math.floor(total / weight);
}

function attackRating(state) {
  return groupMean(state, ["FWD", "MID"]);
}

function defenseRating(state) {
  return groupMean(state, ["DEF", "GK"]);
}

function athleteRating(athlete) {
  return athlete.skill * 3 + athlete.matches * 2;
}

function rankCompare(left, right) {
  const leftRating = athleteRating(left);
  const rightRating = athleteRating(right);
  if (leftRating !== rightRating) {
    return rightRating - leftRating;
  }
  if (left.skill !== right.skill) {
    return right.skill - left.skill;
  }
  return left.id - right.id;
}

function rankedAthletes(state, limit) {
  let cap = limit;
  if (cap > CAPACITY) {
    cap = CAPACITY;
  }
  const ordered = state.roster.slice().sort(rankCompare);
  const result = [];
  let index = 0;
  while (index < ordered.length && index < cap) {
    result.push(ordered[index]);
    index += 1;
  }
  return result;
}

function rankLines(state, limit) {
  const lines = [];
  let position = 1;
  for (const athlete of rankedAthletes(state, limit)) {
    lines.push(`RANK ${position} ${athlete.id} ${athlete.name} ${athleteRating(athlete)}`);
    position += 1;
  }
  lines.push(`END ${position - 1}`);
  return lines;
}

function topRating(state) {
  let best = 0;
  for (const athlete of state.roster) {
    const value = athleteRating(athlete);
    if (value > best) {
      best = value;
    }
  }
  return best;
}

module.exports = {
  groupMean,
  attackRating,
  defenseRating,
  athleteRating,
  rankCompare,
  rankedAthletes,
  rankLines,
  topRating,
};

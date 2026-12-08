"use strict";

const ROLES = ["guard", "wing", "post"];
const DRILLS = ["offense", "defense", "condition"];
const SORTS = ["skill", "stamina", "salary", "id"];
const METRICS = ["rating", "wins", "budget", "roster"];
const TRAIN_COST = 10;
const MAX_STAT = 100;

function domainError(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function makeTeam(id, name, budget) {
  return { id, name, budget, wins: 0, losses: 0, roster: [] };
}

function makeAthlete(id, team, role, skill, stamina, salary) {
  return { id, team, role, skill, stamina, salary };
}

function athleteScore(athlete) {
  return athlete.skill * 3 + athlete.stamina;
}

function teamPower(team, roster) {
  const ordered = roster.slice().sort((left, right) => {
    const scoreDelta = athleteScore(right) - athleteScore(left);
    if (scoreDelta !== 0) {
      return scoreDelta;
    }
    return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
  });
  let total = 0;
  for (let index = 0; index < Math.min(3, ordered.length); index += 1) {
    total += athleteScore(ordered[index]);
  }
  return total + roster.length * 5;
}

function totalStamina(roster) {
  return roster.reduce((total, player) => total + player.stamina, 0);
}

function totalSkill(roster) {
  return roster.reduce((total, player) => total + player.skill, 0);
}

function teamRating(roster) {
  return roster.reduce((total, player) => total + player.skill * 2 + player.stamina, 0);
}

function clamp(value) {
  return Math.min(MAX_STAT, Math.max(0, value));
}

function applyDrill(athlete, drill) {
  let skill = athlete.skill;
  let stamina = athlete.stamina;
  if (drill === "offense") {
    skill += 3;
    stamina -= 1;
  } else if (drill === "defense") {
    skill += 1;
    stamina += 2;
  } else {
    skill -= 1;
    stamina += 4;
  }
  return { skill: clamp(skill), stamina: clamp(stamina) };
}

function median(values) {
  const size = values.length;
  if (size === 0) {
    return 0;
  }
  if (size % 2 === 1) {
    return values[Math.floor(size / 2)];
  }
  return Math.floor((values[size / 2 - 1] + values[size / 2]) / 2);
}

module.exports = {
  ROLES, DRILLS, SORTS, METRICS, TRAIN_COST, MAX_STAT,
  domainError, makeTeam, makeAthlete, athleteScore, teamPower,
  totalStamina, totalSkill, teamRating, applyDrill, median,
};

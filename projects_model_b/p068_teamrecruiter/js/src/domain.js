"use strict";
const ROLES = ["GUARD", "WING", "POST"];
const ROLE_ANY = "ANY";
const SORT_KEYS = ["score", "skill", "age", "fee", "name"];
const ORDERS = ["asc", "desc"];
const MIN_AGE = 16;
const MAX_AGE = 40;
const MIN_RATING = 1;
const MAX_RATING = 99;
const MAX_FEE = 1000000;
const MAX_BUDGET = 100000000;
const MAX_SLOTS = 50;
const MAX_JOURNAL_STEPS = 1000;

function normaliseRole(text) {
  const role = text.toUpperCase();
  return ROLES.includes(role) ? role : null;
}

function ageFactor(age) {
  if (age <= 20) return 100;
  if (age <= 24) return 80;
  if (age <= 28) return 60;
  if (age <= 32) return 40;
  return 20;
}

function overallScore(player) {
  return Math.floor((player.skill * 6 + player.potential * 3 + ageFactor(player.age)) / 10);
}

function createPlayer(id, name, role, age, skill, potential, fee) {
  const player = { id, name, role, age, skill, potential, fee, score: 0 };
  player.score = overallScore(player);
  return player;
}

function clonePlayer(player) {
  return {
    id: player.id, name: player.name, role: player.role, age: player.age,
    skill: player.skill, potential: player.potential, fee: player.fee, score: player.score,
  };
}

function roleOk(role) {
  return ROLES.includes(role);
}

function ratingOk(value) {
  return value >= MIN_RATING && value <= MAX_RATING;
}

module.exports = {
  ROLES, ROLE_ANY, SORT_KEYS, ORDERS, MIN_AGE, MAX_AGE, MIN_RATING, MAX_RATING,
  MAX_FEE, MAX_BUDGET, MAX_SLOTS, MAX_JOURNAL_STEPS,
  normaliseRole, ageFactor, overallScore, createPlayer, clonePlayer, roleOk, ratingOk,
};

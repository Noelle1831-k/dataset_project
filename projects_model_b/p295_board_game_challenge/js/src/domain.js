"use strict";

const DIFFICULTIES = ["easy", "normal", "hard"];
const STATUSES = ["active", "completed", "failed"];
const WEIGHTS = { easy: 1, normal: 2, hard: 3 };
const INIT_KEYS = ["id", "difficulty", "size", "energy", "limit", "target"];

function buildChallenge(values) {
  const [cid, difficulty, size, energy, limit, target] = values;
  if (cid === undefined || !DIFFICULTIES.includes(difficulty)) return null;
  if (size < 4 || size > 12 || energy < 0 || energy > 100) return null;
  if (limit < 1 || limit > 200 || target < 1 || target > 10000) return null;
  return { cid, difficulty, size, energy, initialEnergy: energy, limit, target,
    score: 0, moves: 0, status: "active" };
}

function weightOf(challenge) {
  return WEIGHTS[challenge.difficulty];
}

function weightedOf(challenge) {
  return challenge.score * weightOf(challenge);
}

function progressOf(challenge) {
  return Math.min(Math.floor(challenge.score * 10000 / challenge.target), 10000);
}

function snapshotOf(challenge) {
  return { score: challenge.score, moves: challenge.moves,
    energy: challenge.energy, status: challenge.status };
}

function restoreChallenge(challenge, snapshot) {
  challenge.score = snapshot.score;
  challenge.moves = snapshot.moves;
  challenge.energy = snapshot.energy;
  challenge.status = snapshot.status;
}

function starsFor(challenge) {
  if (challenge.status !== "completed") return 0;
  if (challenge.moves <= Math.floor(challenge.limit / 2) &&
      challenge.energy >= Math.floor(challenge.initialEnergy / 2)) return 3;
  if (challenge.moves <= challenge.limit) return 2;
  return 1;
}

function isFinished(challenge) {
  return challenge.status !== "active";
}

module.exports = { DIFFICULTIES, STATUSES, WEIGHTS, INIT_KEYS, buildChallenge, weightOf,
  weightedOf, progressOf, snapshotOf, restoreChallenge, starsFor, isFinished };

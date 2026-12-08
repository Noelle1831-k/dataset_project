"use strict";

// Domain vocabulary, challenge entities and invariant guards.

const BOARDS = ["ISLAND", "DUNGEON", "TRADE", "SIEGE", "RACE"];
const MISSION_KINDS = ["SURVIVE", "COLLECT", "CONQUER", "ESCORT", "DEFEND"];
const TIERS = ["BROKEN", "FRAGILE", "BALANCED", "STRONG", "ELITE"];
const MAX_MISSIONS = 8;
const MIN_PLAYERS = 2;
const MAX_PLAYERS = 6;
const MIN_DIFFICULTY = 1;
const MAX_DIFFICULTY = 5;
const MAX_RESOURCES = 9999;

function makeChallenge(cid, board, players, difficulty, resources) {
  return { cid, board, players, difficulty, resources, missions: [] };
}

function copyChallenge(challenge) {
  const missions = challenge.missions.map((mission) => ({
    name: mission.name,
    kind: mission.kind,
    target: mission.target,
  }));
  return {
    cid: challenge.cid,
    board: challenge.board,
    players: challenge.players,
    difficulty: challenge.difficulty,
    resources: challenge.resources,
    missions,
  };
}

function missionTargets(challenge) {
  let total = 0;
  for (const mission of challenge.missions) {
    total += mission.target;
  }
  return total;
}

function missionCount(challenge) {
  return challenge.missions.length;
}

function attachMission(challenge, name, kind, target) {
  if (challenge.missions.length >= MAX_MISSIONS) {
    return "LIMIT";
  }
  for (const mission of challenge.missions) {
    if (mission.name === name) {
      return "DUPLICATE";
    }
  }
  challenge.missions.push({ name, kind, target });
  return "";
}

function setConfig(challenge, key, value) {
  if (key === "board") {
    challenge.board = value;
    return "";
  }
  if (key === "players") {
    challenge.players = value;
    return "";
  }
  if (key === "difficulty") {
    challenge.difficulty = value;
    return "";
  }
  if (key === "resources") {
    challenge.resources = value;
    return "";
  }
  return "";
}

function validState(challenge) {
  if (!BOARDS.includes(challenge.board)) {
    return false;
  }
  if (challenge.players < MIN_PLAYERS || challenge.players > MAX_PLAYERS) {
    return false;
  }
  if (challenge.difficulty < MIN_DIFFICULTY || challenge.difficulty > MAX_DIFFICULTY) {
    return false;
  }
  if (challenge.resources < 0 || challenge.resources > MAX_RESOURCES) {
    return false;
  }
  return challenge.missions.length <= MAX_MISSIONS;
}

module.exports = {
  BOARDS,
  MISSION_KINDS,
  TIERS,
  MAX_MISSIONS,
  MIN_PLAYERS,
  MAX_PLAYERS,
  MIN_DIFFICULTY,
  MAX_DIFFICULTY,
  MAX_RESOURCES,
  makeChallenge,
  copyChallenge,
  missionTargets,
  missionCount,
  attachMission,
  setConfig,
  validState,
};

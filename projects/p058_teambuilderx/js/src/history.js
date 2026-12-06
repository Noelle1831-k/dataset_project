"use strict";

const { parseInteger } = require("./parser");
const {
  findTeam,
  findPlayer,
  findPlayerAny,
  removeTeam,
} = require("./store");

const MAX_HISTORY = 1024;

function createHistory() {
  return { actions: [] };
}

function recordAction(history, action) {
  history.actions.push(action);
  while (history.actions.length > MAX_HISTORY) {
    history.actions.shift();
  }
}

function replaceObject(target, snapshot) {
  for (const key of Object.keys(target)) {
    delete target[key];
  }
  Object.assign(target, snapshot);
}

function restoreTeam(state, snapshot) {
  const team = findTeam(state, snapshot.id);
  if (team === null) {
    state.teams.push({ ...snapshot });
    return;
  }
  replaceObject(team, snapshot);
}

function restorePlayer(state, snapshot, active) {
  const player = findPlayerAny(state, snapshot.id);
  if (player === null) {
    state.players.push({ ...snapshot, active: active });
    return;
  }
  replaceObject(player, snapshot);
  player.active = active;
}

function undoOne(state, history) {
  const action = history.actions.pop();
  if (action.kind === "INIT") {
    removeTeam(state, action.teamId);
  } else if (action.kind === "SIGN") {
    const player = findPlayer(state, action.playerId);
    if (player !== null) {
      player.active = false;
    }
    restoreTeam(state, action.team);
  } else if (action.kind === "TRAIN") {
    restoreTeam(state, action.team);
    restorePlayer(state, action.player, true);
  } else if (action.kind === "RELEASE") {
    restoreTeam(state, action.team);
    restorePlayer(state, action.player, true);
  } else if (action.kind === "MATCH") {
    restoreTeam(state, action.teamA);
    restoreTeam(state, action.teamB);
  }
  return true;
}

function cmdUndo(state, history, rawSteps) {
  const steps = parseInteger(rawSteps);
  if (steps === null) {
    return "ERR SYNTAX";
  }
  if (steps < 1 || steps > MAX_HISTORY) {
    return "ERR VALUE";
  }
  let reverted = 0;
  while (reverted < steps && history.actions.length > 0) {
    undoOne(state, history);
    reverted += 1;
  }
  return "OK UNDO " + reverted + " " + history.actions.length;
}

module.exports = { createHistory, recordAction, cmdUndo };

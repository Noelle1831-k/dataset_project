"use strict";

const parser = require("./parser");
const storeApi = require("./store");
const ranking = require("./ranking");

function validProfile(skill, form, exp, strategy) {
  if (skill === null || form === null || exp === null) {
    return false;
  }
  if (!parser.isStrategy(strategy)) {
    return false;
  }
  return skill >= 0 && skill <= 1000 && form >= 0 && form <= 1000 && exp >= 0 && exp <= 1000;
}

function addPlayer(store, pid, name, skill, form, exp, strategy) {
  if (!store.initialized) {
    return { status: "ERR", code: "NO_INIT", player: null };
  }
  if (storeApi.findPlayer(store, pid) !== null) {
    return { status: "ERR", code: "DUP_ID", player: null };
  }
  if (!storeApi.ensureCapacity(store)) {
    return { status: "ERR", code: "CAPACITY", player: null };
  }
  if (!validProfile(skill, form, exp, strategy)) {
    return { status: "ERR", code: "BAD_NUM", player: null };
  }
  const player = storeApi.newPlayer(pid, name, skill, form, exp, strategy);
  store.players.push(player);
  return { status: "OK", code: null, player: player };
}

function recordResult(store, pid, gtype, actual) {
  if (!store.initialized) {
    return { status: "ERR", code: "NO_INIT", detail: null };
  }
  if (!parser.isGameType(gtype)) {
    return { status: "ERR", code: "BAD_TYPE", detail: null };
  }
  if (actual === null || actual < 0 || actual > 1000) {
    return { status: "ERR", code: "BAD_NUM", detail: null };
  }
  const player = storeApi.findPlayer(store, pid);
  if (player === null) {
    return { status: "ERR", code: "NO_PLAYER", detail: null };
  }
  const baseline = ranking.predictScore(player, gtype, 1);
  player.residual += actual - baseline;
  player.games += 1;
  player.actualSum += actual;
  const detail = {
    pid: pid,
    games: player.games,
    bias: ranking.biasOf(player),
    score: ranking.predictScore(player, gtype, 1),
  };
  return { status: "OK", code: null, detail: detail };
}

function duplicateSelection(ids) {
  const seen = [];
  for (const pid of ids) {
    if (seen.indexOf(pid) >= 0) {
      return true;
    }
    seen.push(pid);
  }
  return false;
}

module.exports = { validProfile, addPlayer, recordResult, duplicateSelection };

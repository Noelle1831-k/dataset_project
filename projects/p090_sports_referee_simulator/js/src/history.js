"use strict";

const { MAX_HISTORY, findPlayer } = require("./store");

function depth(stack) {
  return stack.length;
}

function push(stack, record) {
  if (stack.length >= MAX_HISTORY) {
    return false;
  }
  stack.push(record);
  return true;
}

function undo(match, stack) {
  if (stack.length === 0) {
    return ["ERR UNDO"];
  }
  const record = stack.pop();
  const idx = findPlayer(match, record.player);
  if (idx < 0) {
    return ["ERR UNDO"];
  }
  const player = match.players[idx];
  if (record.kind === "SCORE") {
    player.pts -= record.points;
    match.score[record.team] -= record.points;
    if (match.playLog.length > 0) {
      match.playLog.pop();
    }
    if (match.plays > 0) {
      match.plays -= 1;
    }
  } else {
    player.fouls -= 1;
    const opponent = 1 - record.team;
    match.score[opponent] -= record.points;
    if (match.fouls > 0) {
      match.fouls -= 1;
    }
    if (record.ejected) {
      player.ejected = false;
      player.yellow = record.yellowBefore;
    }
  }
  return ["OK UNDO " + record.kind + " " + record.player];
}

module.exports = { depth, push, undo };

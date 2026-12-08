"use strict";

const { createPlayer } = require("./domain");

function createRegistry() {
  const players = Object.create(null);
  const scoreLedger = Object.create(null);

  function count() {
    return Object.keys(players).length;
  }

  function has(playerId) {
    return Object.prototype.hasOwnProperty.call(players, playerId);
  }

  function find(playerId) {
    return has(playerId) ? players[playerId] : undefined;
  }

  function add(playerId, gameCode, skillBp, strategy) {
    if (has(playerId)) {
      return null;
    }
    const player = createPlayer(playerId, gameCode, skillBp, strategy);
    players[playerId] = player;
    if (!scoreLedger[gameCode]) {
      scoreLedger[gameCode] = [];
    }
    return player;
  }

  function remove(playerId) {
    if (!has(playerId)) {
      return false;
    }
    const player = players[playerId];
    delete players[playerId];
    if (player.matches === 0 && (!scoreLedger[player.gameCode] ||
        scoreLedger[player.gameCode].length === 0)) {
      delete scoreLedger[player.gameCode];
    }
    return true;
  }

  function playersForGame(gameCode) {
    return Object.keys(players).sort().filter((id) => {
      return players[id].gameCode === gameCode;
    }).map((id) => players[id]);
  }

  function appendScore(gameCode, score) {
    if (!scoreLedger[gameCode]) {
      scoreLedger[gameCode] = [];
    }
    scoreLedger[gameCode].push(score);
  }

  function popScore(gameCode) {
    const bucket = scoreLedger[gameCode];
    if (!bucket || bucket.length === 0) {
      return null;
    }
    return bucket.pop();
  }

  function scoresFor(gameCode) {
    return (scoreLedger[gameCode] || []).slice();
  }

  return {
    count,
    has,
    find,
    add,
    remove,
    playersForGame,
    appendScore,
    popScore,
    scoresFor
  };
}

module.exports = { createRegistry };

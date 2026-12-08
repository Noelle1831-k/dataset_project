"use strict";

const { createPlayer } = require("./domain");

// Indexed repository: id map plus a game -> id bucket index.

function createRegistry() {
  const players = new Map();
  const games = new Map();
  const counters = { registered: 0, removed: 0, updates: 0, rollbacks: 0 };

  function add(player) {
    if (players.has(player.pid)) {
      return false;
    }
    players.set(player.pid, player);
    const bucket = games.get(player.game) || [];
    bucket.push(player.pid);
    games.set(player.game, bucket);
    counters.registered += 1;
    return true;
  }

  function get(pid) {
    return players.get(pid) || null;
  }

  function remove(pid) {
    const player = players.get(pid) || null;
    if (player === null) {
      return null;
    }
    players.delete(pid);
    const bucket = games.get(player.game) || [];
    const index = bucket.indexOf(pid);
    if (index >= 0) {
      bucket.splice(index, 1);
    }
    if (bucket.length === 0) {
      games.delete(player.game);
    }
    counters.removed += 1;
    return player;
  }

  function restore(pid, name, game, score, plays) {
    const player = createPlayer(pid, name, game);
    player.score = score;
    player.plays = plays;
    players.set(pid, player);
    const bucket = games.get(game) || [];
    bucket.push(pid);
    games.set(game, bucket);
    counters.rollbacks += 1;
    return player;
  }

  function gamePlayers(game) {
    const bucket = games.get(game) || [];
    return bucket.filter((pid) => players.has(pid)).map((pid) => players.get(pid));
  }

  function total() {
    return players.size;
  }

  function hasGame(game) {
    const bucket = games.get(game) || [];
    return bucket.length > 0;
  }

  return { players, games, counters, add, get, remove, restore, gamePlayers, total, hasGame };
}

module.exports = { createRegistry };

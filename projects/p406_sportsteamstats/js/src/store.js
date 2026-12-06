"use strict";

const MAX_GAMES = 4096;

class Game {
  constructor(gid, team, goals, assists, shots, possession) {
    this.gid = gid;
    this.team = team;
    this.goals = goals;
    this.assists = assists;
    this.shots = shots;
    this.possession = possession;
  }

  points() {
    return this.goals * 3;
  }

  clone() {
    return new Game(this.gid, this.team, this.goals, this.assists, this.shots, this.possession);
  }
}

class Store {
  constructor(capacity) {
    this.games = new Map();
    this.order = [];
    this.capacity = capacity === undefined ? MAX_GAMES : capacity;
  }

  find(gid) {
    const game = this.games.get(gid);
    return game === undefined ? null : game;
  }

  has(gid) {
    return this.games.has(gid);
  }

  insert(game) {
    if (this.games.size >= this.capacity) {
      return false;
    }
    this.games.set(game.gid, game);
    this.order.push(game.gid);
    return true;
  }

  remove(gid) {
    if (!this.games.has(gid)) {
      return null;
    }
    const game = this.games.get(gid);
    this.games.delete(gid);
    const trimmed = [];
    for (let i = 0; i < this.order.length; i += 1) {
      if (this.order[i] !== gid) {
        trimmed.push(this.order[i]);
      }
    }
    this.order = trimmed;
    return game;
  }

  replace(game) {
    if (!this.games.has(game.gid)) {
      return false;
    }
    this.games.set(game.gid, game);
    return true;
  }

  size() {
    return this.games.size;
  }

  allGames() {
    const rows = [];
    for (let i = 0; i < this.order.length; i += 1) {
      const game = this.games.get(this.order[i]);
      if (game !== undefined) {
        rows.push(game);
      }
    }
    return rows;
  }

  teams() {
    const names = [];
    const rows = this.allGames();
    for (let i = 0; i < rows.length; i += 1) {
      if (names.indexOf(rows[i].team) < 0) {
        names.push(rows[i].team);
      }
    }
    return names;
  }

  byTeam(team) {
    const rows = [];
    const all = this.allGames();
    for (let i = 0; i < all.length; i += 1) {
      if (all[i].team === team) {
        rows.push(all[i]);
      }
    }
    return rows;
  }
}

module.exports = { Game, Store, MAX_GAMES };

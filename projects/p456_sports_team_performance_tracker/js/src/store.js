"use strict";

const MAX_TEAMS = 256;
const MAX_GAMES = 4096;

class Store {
  constructor() {
    this.teams = [];
    this.games = [];
    this.teamCount = 0;
    this.gameCount = 0;
  }

  findTeam(tid) {
    for (let i = 0; i < this.teams.length; i += 1) {
      const team = this.teams[i];
      if (team.active && team.tid === tid) {
        return team;
      }
    }
    return null;
  }

  findGame(gid) {
    for (let i = 0; i < this.games.length; i += 1) {
      const game = this.games[i];
      if (game.active && game.gid === gid) {
        return game;
      }
    }
    return null;
  }

  addTeam(tid, name) {
    if (this.findTeam(tid) !== null) {
      return false;
    }
    if (this.teams.length >= MAX_TEAMS) {
      return false;
    }
    this.teams.push({ tid, name, active: true });
    this.teamCount += 1;
    return true;
  }

  addGame(gid, tid, goals, assists, shots, poss) {
    if (this.findGame(gid) !== null) {
      return false;
    }
    if (this.games.length >= MAX_GAMES) {
      return false;
    }
    this.games.push({ gid, tid, goals, assists, shots, poss, active: true });
    this.gameCount += 1;
    return true;
  }

  removeGame(gid) {
    const game = this.findGame(gid);
    if (game === null) {
      return false;
    }
    game.active = false;
    this.gameCount -= 1;
    return true;
  }

  removeTeam(tid) {
    const team = this.findTeam(tid);
    if (team === null) {
      return false;
    }
    for (let i = 0; i < this.games.length; i += 1) {
      const game = this.games[i];
      if (game.active && game.tid === tid) {
        game.active = false;
        this.gameCount -= 1;
      }
    }
    team.active = false;
    this.teamCount -= 1;
    return true;
  }

  gamesOf(tid) {
    const result = [];
    for (let i = 0; i < this.games.length; i += 1) {
      const game = this.games[i];
      if (game.active && game.tid === tid) {
        result.push(game);
      }
    }
    return result;
  }
}

module.exports = { MAX_GAMES, MAX_TEAMS, Store };

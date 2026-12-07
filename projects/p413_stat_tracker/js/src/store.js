"use strict";

function clone_player(player) {
  return {
    id: player.id,
    name: player.name,
    goals: player.goals,
    assists: player.assists,
    saves: player.saves
  };
}

class Store {
  constructor() {
    this.players = new Map();
  }

  reset() {
    this.players = new Map();
  }

  has(player_id) {
    return this.players.has(player_id);
  }

  get(player_id) {
    return this.players.get(player_id);
  }

  add(player_id, name, goals, assists, saves) {
    this.players.set(player_id, {
      id: player_id,
      name,
      goals,
      assists,
      saves
    });
  }

  update(player_id, goals, assists, saves) {
    const player = this.players.get(player_id);
    player.goals = goals;
    player.assists = assists;
    player.saves = saves;
  }

  remove(player_id) {
    this.players.delete(player_id);
  }

  all_players() {
    const roster = Array.from(this.players.values());
    roster.sort((left, right) => left.id - right.id);
    return roster;
  }

  count() {
    return this.players.size;
  }

  snapshot() {
    return this.all_players().map((player) => clone_player(player));
  }

  restore(snapshot) {
    this.players = new Map();
    for (const saved of snapshot) {
      this.players.set(saved.id, clone_player(saved));
    }
  }
}

module.exports = { clone_player, Store };

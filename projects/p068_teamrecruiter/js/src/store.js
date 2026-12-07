const MAX_POOL = 2048;

class Player {
  constructor(pid, name, role, skill, potential, cost) {
    this.id = pid;
    this.name = name;
    this.role = role;
    this.skill = skill;
    this.potential = potential;
    this.cost = cost;
    this.signed = false;
  }

  copy() {
    const clone = new Player(this.id, this.name, this.role, this.skill,
      this.potential, this.cost);
    clone.signed = this.signed;
    return clone;
  }
}

class State {
  constructor() {
    this.initialized = false;
    this.budget = 0;
    this.cap = 0;
    this.players = [];
    this.history = [];
  }

  reset(budget, cap) {
    this.initialized = true;
    this.budget = budget;
    this.cap = cap;
    this.players = [];
    this.history = [];
  }

  find(pid) {
    for (let index = 0; index < this.players.length; index += 1) {
      if (this.players[index].id === pid) {
        return this.players[index];
      }
    }
    return null;
  }

  findIndex(pid) {
    for (let index = 0; index < this.players.length; index += 1) {
      if (this.players[index].id === pid) {
        return index;
      }
    }
    return -1;
  }

  addPlayer(player) {
    this.players.push(player);
    return true;
  }

  removeAt(index) {
    if (index < 0 || index >= this.players.length) {
      return null;
    }
    return this.players.splice(index, 1)[0];
  }

  rosterCount() {
    let count = 0;
    for (const player of this.players) {
      if (player.signed) {
        count += 1;
      }
    }
    return count;
  }

  unsigned() {
    return this.players.filter((player) => !player.signed);
  }

  signedPlayers() {
    return this.players.filter((player) => player.signed);
  }

  roleTotals() {
    const totals = {};
    for (const player of this.unsigned()) {
      const value = player.skill * 3 + player.potential * 2 - player.cost;
      if (totals[player.role] === undefined) {
        totals[player.role] = value;
      } else {
        totals[player.role] += value;
      }
    }
    return totals;
  }
}

module.exports = { MAX_POOL, Player, State };

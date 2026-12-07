// Entity containers, indexing and the deterministic LCG die source.
const MAX_TIERS = 8;
const MAX_PLAYERS = 64;
const LCG_MOD = 2147483648n;
const LCG_MULT = 1103515245n;
const LCG_INC = 12345n;

class Player {
  constructor(pid, name) {
    this.pid = pid;
    this.name = name;
    this.tokens = 0;
    this.score = 0;
    this.rolls = 0;
  }

  clone() {
    const copy = new Player(this.pid, this.name);
    copy.tokens = this.tokens;
    copy.score = this.score;
    copy.rolls = this.rolls;
    return copy;
  }
}

class RollRecord {
  constructor(pid, d1, d2, gain) {
    this.pid = pid;
    this.d1 = d1;
    this.d2 = d2;
    this.gain = gain;
  }

  clone() {
    return new RollRecord(this.pid, this.d1, this.d2, this.gain);
  }
}

class Game {
  constructor(seed) {
    this.seed = seed;
    this.tiers = [];
    this.players = [];
    this.rolls = [];
    this.index = new Map();
  }

  hasPlayer(pid) {
    return this.index.has(pid);
  }

  getPlayer(pid) {
    if (!this.index.has(pid)) {
      return undefined;
    }
    return this.index.get(pid);
  }

  addPlayer(pid, name) {
    const player = new Player(pid, name);
    this.players.push(player);
    this.index.set(pid, player);
    return player;
  }

  addTier(value) {
    this.tiers.push(value);
    return this.tiers.length;
  }

  tierSum() {
    let total = 0;
    for (let i = 0; i < this.tiers.length; i += 1) {
      total += this.tiers[i];
    }
    return total;
  }

  capacityOk() {
    return this.players.length < MAX_PLAYERS;
  }

  recordRoll(record) {
    this.rolls.push(record);
    return this.rolls.length;
  }

  nextDie() {
    const next = (BigInt(this.seed) * LCG_MULT + LCG_INC) % LCG_MOD;
    this.seed = Number(next);
    return 1 + (this.seed % 6);
  }

  snapshot() {
    const state = new Game(this.seed);
    for (let i = 0; i < this.tiers.length; i += 1) {
      state.tiers.push(this.tiers[i]);
    }
    for (let i = 0; i < this.players.length; i += 1) {
      const copy = this.players[i].clone();
      state.players.push(copy);
      state.index.set(copy.pid, copy);
    }
    for (let i = 0; i < this.rolls.length; i += 1) {
      state.rolls.push(this.rolls[i].clone());
    }
    return state;
  }

  restore(state) {
    this.seed = state.seed;
    this.tiers = state.tiers.slice();
    this.players = [];
    this.index = new Map();
    for (let i = 0; i < state.players.length; i += 1) {
      const copy = state.players[i].clone();
      this.players.push(copy);
      this.index.set(copy.pid, copy);
    }
    this.rolls = state.rolls.map((record) => record.clone());
  }
}

module.exports = { MAX_TIERS, MAX_PLAYERS, Player, RollRecord, Game };

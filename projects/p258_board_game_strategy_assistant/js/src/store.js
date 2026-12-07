const BOARD_SIZE = 24;
const BOARD_SCORE = [
  6, -2, 3, 0, 8, -4, 5, 1, -6, 7, 2, -1,
  9, -3, 4, 6, -5, 10, 0, 3, -7, 5, 2, 8,
];
const BOARD_ENERGY = [
  2, 4, -1, 0, -4, 3, -2, 1, 5, -3, 2, -1,
  -5, 2, 0, -2, 4, -4, 1, -1, 6, -2, 2, -5,
];

function boardScore(index) {
  return BOARD_SCORE[index];
}

function boardEnergy(index) {
  return BOARD_ENERGY[index];
}

class Player {
  constructor(pid) {
    this.pid = pid;
    this.pos = 0;
    this.energy = 20;
    this.score = 0;
    this.laps = 0;
    this.moves = 0;
  }

  clone() {
    const copy = new Player(this.pid);
    copy.pos = this.pos;
    copy.energy = this.energy;
    copy.score = this.score;
    copy.laps = this.laps;
    copy.moves = this.moves;
    return copy;
  }
}

class GameState {
  constructor() {
    this.initialized = false;
    this.target = 0;
    this.players = new Map();
  }

  reset(playerCount, target) {
    this.initialized = true;
    this.target = target;
    this.players = new Map();
    for (let pid = 1; pid <= playerCount; pid += 1) {
      this.players.set(pid, new Player(pid));
    }
  }

  find(pid) {
    return this.players.get(pid);
  }

  remove(pid) {
    this.players.delete(pid);
  }

  count() {
    return this.players.size;
  }

  playerList() {
    return Array.from(this.players.values());
  }
}

module.exports = { BOARD_SIZE, boardScore, boardEnergy, Player, GameState };

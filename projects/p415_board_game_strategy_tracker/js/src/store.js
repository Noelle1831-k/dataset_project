const MAX_PLAYS = 10000;
const MAX_TARGET = 1000000;
const MAX_TURNS = 100000;
const MAX_POINTS = 100000;
const MAX_RISK = 1000;

function makePlay(id, name, points, risk, turn) {
  return { id: id, name: name, points: points, risk: risk, turn: turn };
}

function copyPlay(play) {
  return makePlay(play.id, play.name, play.points, play.risk, play.turn);
}

class Store {
  constructor() {
    this.reset();
  }

  reset() {
    this.active = false;
    this.name = "";
    this.target = 0;
    this.maxTurns = 0;
    this.plays = [];
    this.turnSeq = 0;
  }

  init(name, target, maxTurns) {
    if (this.active) {
      return false;
    }
    this.active = true;
    this.name = name;
    this.target = target;
    this.maxTurns = maxTurns;
    this.plays = [];
    this.turnSeq = 0;
    return true;
  }

  count() {
    return this.plays.length;
  }

  atCapacity() {
    return this.plays.length >= MAX_PLAYS;
  }

  freeSlots() {
    return MAX_PLAYS - this.plays.length;
  }

  indexOf(pid) {
    for (let i = 0; i < this.plays.length; i += 1) {
      if (this.plays[i].id === pid) {
        return i;
      }
    }
    return -1;
  }

  has(pid) {
    return this.indexOf(pid) >= 0;
  }

  nextTurn() {
    this.turnSeq += 1;
    return this.turnSeq;
  }

  insert(play) {
    let pos = this.plays.length;
    for (let i = 0; i < this.plays.length; i += 1) {
      if (this.plays[i].turn > play.turn) {
        pos = i;
        break;
      }
    }
    this.plays.splice(pos, 0, play);
    return pos;
  }

  removeAt(idx) {
    this.plays.splice(idx, 1);
  }
}

module.exports = {
  MAX_PLAYS,
  MAX_TARGET,
  MAX_TURNS,
  MAX_POINTS,
  MAX_RISK,
  makePlay,
  copyPlay,
  Store,
};

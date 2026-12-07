"use strict";

const MAX_HISTORY = 8192;

function pack(game, cr, cc, ct) {
  return [
    game.pr,
    game.pc,
    game.score,
    game.ticks,
    game.moves,
    game.blocked,
    game.completed,
    game.stars,
    game.totTicks,
    game.totMoves,
    game.totBlocked,
    game.totStars,
    cr,
    cc,
    ct,
  ];
}

function unpack(game, entry) {
  game.pr = entry[0];
  game.pc = entry[1];
  game.score = entry[2];
  game.ticks = entry[3];
  game.moves = entry[4];
  game.blocked = entry[5];
  game.completed = entry[6];
  game.stars = entry[7];
  game.totTicks = entry[8];
  game.totMoves = entry[9];
  game.totBlocked = entry[10];
  game.totStars = entry[11];
  if (entry[14] >= 0) {
    game.put(entry[12], entry[13], entry[14]);
  }
}

class History {
  constructor() {
    this.entries = [];
  }

  clear() {
    this.entries = [];
  }

  depth() {
    return this.entries.length;
  }

  record(game, cr = -1, cc = -1, ct = -1) {
    if (this.entries.length >= MAX_HISTORY) {
      this.entries.shift();
    }
    this.entries.push(pack(game, cr, cc, ct));
  }

  undo(game) {
    if (this.entries.length === 0) {
      return null;
    }
    const entry = this.entries.pop();
    unpack(game, entry);
    return "UNDO " + game.pr + " " + game.pc + " " + game.score + " " + game.ticks;
  }
}

module.exports = { History, MAX_HISTORY };

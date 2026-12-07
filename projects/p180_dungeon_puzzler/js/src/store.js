"use strict";

class Puzzle {
  constructor(pid, room, kind, difficulty, reward) {
    this.pid = pid;
    this.room = room;
    this.kind = kind;
    this.difficulty = difficulty;
    this.reward = reward;
    this.hints = 0;
    this.solved = 0;
  }
}

class Store {
  constructor() {
    this.rooms = 0;
    this.gold = 0;
    this.score = 0;
    this.moves = 0;
    this.room = 1;
    this.seq = 0;
    this.ready = false;
    this.puzzles = [];
    this.index = new Map();
  }

  reset(rooms, gold) {
    this.rooms = rooms;
    this.gold = gold;
    this.score = 0;
    this.moves = 0;
    this.room = 1;
    this.seq = 0;
    this.ready = true;
    this.puzzles = [];
    this.index = new Map();
  }

  add(room, kind, difficulty, reward) {
    this.seq += 1;
    const puzzle = new Puzzle(this.seq, room, kind, difficulty, reward);
    this.puzzles.push(puzzle);
    this.index.set(puzzle.pid, puzzle);
    return puzzle.pid;
  }

  find(pid) {
    if (this.index.has(pid)) {
      return this.index.get(pid);
    }
    return null;
  }

  unsolved() {
    const out = [];
    for (let i = 0; i < this.puzzles.length; i += 1) {
      if (this.puzzles[i].solved === 0) {
        out.push(this.puzzles[i]);
      }
    }
    return out;
  }

  snapshot() {
    const rows = [];
    for (let i = 0; i < this.puzzles.length; i += 1) {
      const p = this.puzzles[i];
      rows.push([p.pid, p.room, p.kind, p.difficulty, p.reward, p.hints, p.solved]);
    }
    return {
      rooms: this.rooms,
      gold: this.gold,
      score: this.score,
      moves: this.moves,
      room: this.room,
      seq: this.seq,
      ready: this.ready,
      rows: rows,
    };
  }

  restore(snap) {
    this.rooms = snap.rooms;
    this.gold = snap.gold;
    this.score = snap.score;
    this.moves = snap.moves;
    this.room = snap.room;
    this.seq = snap.seq;
    this.ready = snap.ready;
    this.puzzles = [];
    this.index = new Map();
    for (let i = 0; i < snap.rows.length; i += 1) {
      const row = snap.rows[i];
      const puzzle = new Puzzle(row[0], row[1], row[2], row[3], row[4]);
      puzzle.hints = row[5];
      puzzle.solved = row[6];
      this.puzzles.push(puzzle);
      this.index.set(puzzle.pid, puzzle);
    }
  }
}

module.exports = { Puzzle, Store };

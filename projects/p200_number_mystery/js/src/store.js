"use strict";

const { compareIds } = require("./parser");

const MOD_SEQ = 1000003;
const MOD_PROD = 1000000007;
const MAX_LEVELS = 64;
const MAX_HINTS = 3;
const MAX_UNDO = 100;

class Level {
  constructor(lid, gen, op, a, b, n) {
    this.id = lid;
    this.gen = gen;
    this.op = op;
    this.a = a;
    this.b = b;
    this.n = n;
    this.seq = buildSequence(gen, a, b, n);
    this.answer = computeAnswer(op, this.seq);
    this.solved = false;
    this.attempts = 0;
    this.hints = 0;
    this.score = 0;
  }

  snapshot() {
    return { solved: this.solved, attempts: this.attempts, hints: this.hints, score: this.score };
  }

  restore(snap) {
    this.solved = snap.solved;
    this.attempts = snap.attempts;
    this.hints = snap.hints;
    this.score = snap.score;
  }
}

function buildSequence(gen, a, b, n) {
  const seq = [];
  if (gen === "LIN") {
    let cur = a % MOD_SEQ;
    for (let i = 0; i < n; i += 1) {
      seq.push(cur);
      cur = (cur + b) % MOD_SEQ;
    }
    return seq;
  }
  if (gen === "ALT") {
    for (let i = 0; i < n; i += 1) {
      const half = Math.floor(i / 2);
      let val;
      if (i % 2 === 0) {
        val = a + half * b;
      } else {
        val = a - (half + 1) * b;
      }
      seq.push(Math.abs(val) % MOD_SEQ);
    }
    return seq;
  }
  if (gen === "GEO") {
    let cur = a % MOD_SEQ;
    const mult = b % 97 + 1;
    for (let i = 0; i < n; i += 1) {
      seq.push(cur);
      cur = (cur * mult) % MOD_SEQ;
    }
    return seq;
  }
  const first = a % MOD_SEQ;
  const second = (a + b) % MOD_SEQ;
  if (n === 1) {
    return [first];
  }
  seq.push(first, second);
  let i = 2;
  while (i < n) {
    seq.push((seq[i - 1] + seq[i - 2]) % MOD_SEQ);
    i += 1;
  }
  return seq;
}

function computeAnswer(op, seq) {
  if (op === "SUM") {
    let total = 0;
    for (let i = 0; i < seq.length; i += 1) {
      total += seq[i];
    }
    return total;
  }
  if (op === "PRODX") {
    let prod = 1;
    for (let i = 0; i < seq.length; i += 1) {
      prod = (prod * (seq[i] % MOD_PROD)) % MOD_PROD;
    }
    return prod;
  }
  if (op === "MAXGAP") {
    let best = 0;
    for (let i = 1; i < seq.length; i += 1) {
      const gap = Math.abs(seq[i] - seq[i - 1]);
      if (gap > best) {
        best = gap;
      }
    }
    return best;
  }
  let count = 0;
  for (let i = 0; i < seq.length; i += 1) {
    if (seq[i] % 2 === 0) {
      count += 1;
    }
  }
  return count;
}

class Store {
  constructor() {
    this.levels = new Map();
    this.history = [];
  }

  count() {
    return this.levels.size;
  }

  has(lid) {
    return this.levels.has(lid);
  }

  get(lid) {
    return this.levels.has(lid) ? this.levels.get(lid) : null;
  }

  add(level) {
    this.levels.set(level.id, level);
  }

  remove(lid) {
    this.levels.delete(lid);
  }

  ids() {
    const keys = [];
    for (const key of this.levels.keys()) {
      keys.push(key);
    }
    keys.sort(compareIds);
    return keys;
  }

  ordered() {
    const list = [];
    for (const key of this.ids()) {
      list.push(this.levels.get(key));
    }
    return list;
  }

  solved() {
    const list = [];
    for (const level of this.ordered()) {
      if (level.solved) {
        list.push(level);
      }
    }
    return list;
  }

  totals() {
    let hints = 0;
    let attempts = 0;
    let score = 0;
    for (const level of this.ordered()) {
      hints += level.hints;
      attempts += level.attempts;
      score += level.score;
    }
    return { score: score, hints: hints, attempts: attempts };
  }
}

module.exports = {
  MOD_SEQ,
  MOD_PROD,
  MAX_LEVELS,
  MAX_HINTS,
  MAX_UNDO,
  Level,
  Store,
  buildSequence,
  computeAnswer,
};

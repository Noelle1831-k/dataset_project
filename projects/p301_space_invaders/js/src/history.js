// Bounded undo stack storing full world snapshots.

const store = require("./store");
const MAX_DEPTH = 64;

function copyEntity(ent) {
  const clone = new store.Entity(ent.eid, ent.kind, ent.x, ent.y, ent.hp, ent.score);
  clone.active = ent.active;
  return clone;
}

function copyShot(shot) {
  return new store.Shot(shot.pid, shot.owner, shot.x, shot.y, shot.dy, shot.power);
}

class Snapshot {
  constructor(w) {
    this.width = w.width;
    this.height = w.height;
    this.tick = w.tick;
    this.score = w.score;
    this.kills = w.kills;
    this.losses = w.losses;
    this.nextPid = w.nextPid;
    this.entities = w.entities.map(copyEntity);
    this.shots = w.shots.map(copyShot);
  }
}

class History {
  constructor() {
    this.stack = [];
  }

  push(w) {
    this.stack.push(new Snapshot(w));
    while (this.stack.length > MAX_DEPTH) {
      this.stack.shift();
    }
  }

  depth() {
    return this.stack.length;
  }

  clear() {
    this.stack = [];
  }

  restore(w, snap) {
    w.width = snap.width;
    w.height = snap.height;
    w.tick = snap.tick;
    w.score = snap.score;
    w.kills = snap.kills;
    w.losses = snap.losses;
    w.nextPid = snap.nextPid;
    w.entities = snap.entities.map(copyEntity);
    w.shots = snap.shots.map(copyShot);
  }
}

function undo(w, hist, n) {
  if (n > hist.depth()) {
    return "ERR LIMIT";
  }
  let applied = 0;
  while (applied < n && hist.stack.length > 0) {
    const snap = hist.stack.pop();
    hist.restore(w, snap);
    applied += 1;
  }
  if (applied === 0) {
    return "ERR LIMIT";
  }
  return `OK UNDO ${applied}`;
}

module.exports = { MAX_DEPTH, Snapshot, History, undo };

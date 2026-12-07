"use strict";

const UNDO_LIMIT = 50;

function copyStore(state) {
  const players = {};
  const keys = Object.keys(state.players);
  for (let i = 0; i < keys.length; i += 1) {
    const src = state.players[keys[i]];
    const recs = {};
    const rkeys = Object.keys(src.recs);
    for (let j = 0; j < rkeys.length; j += 1) {
      const rec = src.recs[rkeys[j]];
      recs[rkeys[j]] = {
        match: rec.match,
        points: rec.points,
        minutes: rec.minutes,
        assists: rec.assists,
      };
    }
    players[keys[i]] = {
      id: src.id,
      name: src.name,
      team: src.team,
      role: src.role,
      recs: recs,
    };
  }
  return { players: players };
}

class History {
  constructor(limit) {
    this.limit = limit === undefined ? UNDO_LIMIT : limit;
    this.stack = [];
  }

  snapshot(state, action) {
    this.stack.push({ action: action, state: copyStore(state) });
    while (this.stack.length > this.limit) {
      this.stack.shift();
    }
  }

  undo(state) {
    if (this.stack.length === 0) {
      return null;
    }
    const entry = this.stack.pop();
    state.players = entry.state.players;
    return entry.action;
  }

  depth() {
    return this.stack.length;
  }
}

module.exports = { UNDO_LIMIT, copyStore, History };

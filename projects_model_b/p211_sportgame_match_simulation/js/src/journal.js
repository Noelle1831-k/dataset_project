"use strict";

function createJournal() {
  const stacks = new Map();
  let checkpointsTotal = 0;
  let undosTotal = 0;

  function push(mid, snap) {
    if (!stacks.has(mid)) {
      stacks.set(mid, []);
    }
    const stack = stacks.get(mid);
    stack.push(snap);
    checkpointsTotal += 1;
    return stack.length;
  }

  function depth(mid) {
    return stacks.has(mid) ? stacks.get(mid).length : 0;
  }

  function rollback(match, count) {
    if (!stacks.has(match.mid)) {
      stacks.set(match.mid, []);
    }
    const stack = stacks.get(match.mid);
    let applied = 0;
    while (applied < count && stack.length > 0) {
      const snap = stack.pop();
      match.tick = snap.tick;
      match.score = { home: snap.score.home, away: snap.score.away };
      match.stats = {
        home: Object.assign({}, snap.stats.home),
        away: Object.assign({}, snap.stats.away),
      };
      match.events.length = snap.events;
      match.undos += 1;
      applied += 1;
    }
    undosTotal += applied;
    return applied;
  }

  function drop(mid) {
    if (stacks.has(mid)) {
      stacks.delete(mid);
    }
  }

  function totalCheckpoints() {
    return checkpointsTotal;
  }

  function totalUndos() {
    return undosTotal;
  }

  function historyLine() {
    return `JOURNAL checkpoints=${checkpointsTotal} undos=${undosTotal} tracks=${stacks.size}`;
  }

  return {
    push, depth, rollback, drop,
    totalCheckpoints, totalUndos, historyLine,
  };
}

module.exports = { createJournal };

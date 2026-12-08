// Indexed dungeon repository with aggregate counters.
function createRegistry() {
  const items = new Map();
  const order = [];

  function exists(ident) {
    return items.has(ident);
  }

  function get(ident) {
    return items.get(ident);
  }

  function add(dungeon) {
    if (items.has(dungeon.ident)) {
      return false;
    }
    items.set(dungeon.ident, dungeon);
    order.push(dungeon.ident);
    return true;
  }

  function count() {
    return items.size;
  }

  function allDungeons() {
    const out = [];
    for (let index = 0; index < order.length; index += 1) {
      const item = items.get(order[index]);
      if (item !== undefined) {
        out.push(item);
      }
    }
    return out;
  }

  function sumRuns() {
    let total = 0;
    for (const item of items.values()) {
      total += item.runs;
    }
    return total;
  }

  function sumCleared() {
    let total = 0;
    for (const item of items.values()) {
      total += item.totalCleared;
    }
    return total;
  }

  function leader() {
    let best = undefined;
    let bestScore = 0;
    for (const item of allDungeons()) {
      if (item.runs === 0) {
        continue;
      }
      if (best === undefined) {
        best = item;
        bestScore = item.lastScore;
      } else if (item.lastScore > bestScore) {
        best = item;
        bestScore = item.lastScore;
      } else if (item.lastScore === bestScore && item.ident < best.ident) {
        best = item;
        bestScore = item.lastScore;
      }
    }
    return best;
  }

  function scored() {
    const out = [];
    for (const item of allDungeons()) {
      if (item.runs > 0) {
        out.push(item);
      }
    }
    return out;
  }

  return { exists, get, add, count, allDungeons, sumRuns, sumCleared, leader, scored };
}

module.exports = { createRegistry };

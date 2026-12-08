"use strict";

// Newest-first mutation journal holding compact before-images for rollback.

function createJournal(limit = 4096) {
  const entries = [];

  function push(entry) {
    if (entries.length >= limit) {
      entries.shift();
    }
    entries.push(entry);
  }

  function recordRegister(pid) {
    push(["register", pid, null]);
  }

  function recordUpdate(pid, state) {
    push(["update", pid, state]);
  }

  function recordRemove(player, state) {
    const image = [player.pid, player.name, player.game, state[0], state[1]];
    push(["remove", player.pid, image]);
  }

  function depth() {
    return entries.length;
  }

  function revert(count, registry) {
    let applied = 0;
    while (applied < count && entries.length > 0) {
      const [kind, pid, payload] = entries.pop();
      if (kind === "register") {
        registry.remove(pid);
      } else if (kind === "update") {
        const player = registry.get(pid);
        if (player !== null) {
          player.score = payload[0];
          player.plays = payload[1];
        }
      } else {
        registry.restore(payload[0], payload[1], payload[2], payload[3], payload[4]);
      }
      applied += 1;
    }
    registry.counters.rollbacks += applied;
    return applied;
  }

  return { entries, recordRegister, recordUpdate, recordRemove, depth, revert };
}

module.exports = { createJournal };

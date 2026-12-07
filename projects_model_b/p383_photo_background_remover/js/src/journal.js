// Bounded snapshot log used by deterministic rollback replay.

const JOURNAL_CAP = 8;

function createJournal(cap = JOURNAL_CAP) {
  const states = [];

  function push(photo) {
    const snapshot = {
      colors: photo.colors.slice(),
      masks: photo.masks.slice(),
      version: photo.version,
    };
    states.push(snapshot);
    if (states.length > cap) {
      states.shift();
    }
  }

  function depth() {
    return states.length;
  }

  function rollback(photo, steps) {
    if (steps < 1) {
      return false;
    }
    if (steps >= states.length) {
      return false;
    }
    const target = states[states.length - 1 - steps];
    photo.colors = target.colors.slice();
    photo.masks = target.masks.slice();
    photo.version = target.version;
    states.splice(states.length - steps, steps);
    return true;
  }

  return { push, depth, rollback };
}

module.exports = { JOURNAL_CAP, createJournal };

// Domain entities, kind constants and invariant helpers.
const TRAP = "TRAP";
const PUZZLE = "PUZZLE";
const MONSTER = "MONSTER";
const KINDS = [TRAP, PUZZLE, MONSTER];
const JOURNAL_LIMIT = 32;
const BALANCE_LOW = 3500;
const BALANCE_HIGH = 6500;
const ALERT_THREAT = 60;

function isKind(kind) {
  return KINDS.indexOf(kind) !== -1;
}

function createEncounter(kind, threat, reward) {
  function effectiveThreat() {
    if (kind === TRAP) {
      return threat + 10;
    }
    if (kind === PUZZLE) {
      return threat > 5 ? threat - 5 : 0;
    }
    return threat + 5;
  }
  return { kind, threat, reward, effectiveThreat };
}

function createDungeon(ident, depth, gold) {
  const rooms = [];
  for (let slot = 0; slot < depth; slot += 1) {
    rooms.push(null);
  }
  const self = {
    ident,
    depth,
    gold,
    rooms,
    runs: 0,
    lastScore: 0,
    lastOutcome: "",
    totalCleared: 0,
  };

  self.filledCount = () => {
    let total = 0;
    for (let slot = 0; slot < self.rooms.length; slot += 1) {
      if (self.rooms[slot] !== null) {
        total += 1;
      }
    }
    return total;
  };

  self.snapshot = () => ({
    rooms: self.rooms.slice(),
    runs: self.runs,
    lastScore: self.lastScore,
    lastOutcome: self.lastOutcome,
    totalCleared: self.totalCleared,
  });

  self.restore = (snap) => {
    self.rooms = snap.rooms.slice();
    self.runs = snap.runs;
    self.lastScore = snap.lastScore;
    self.lastOutcome = snap.lastOutcome;
    self.totalCleared = snap.totalCleared;
  };

  return self;
}

module.exports = {
  TRAP,
  PUZZLE,
  MONSTER,
  KINDS,
  JOURNAL_LIMIT,
  BALANCE_LOW,
  BALANCE_HIGH,
  ALERT_THREAT,
  isKind,
  createEncounter,
  createDungeon,
};

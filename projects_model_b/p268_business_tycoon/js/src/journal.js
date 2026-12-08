// Bounded snapshot journal used for deterministic transaction rollback.
const { ProtocolError } = require("./lexer");

const JOURNAL_LIMIT = 512;

function createJournal() {
  const snapshots = [];

  function count() {
    return snapshots.length;
  }

  function record(state) {
    if (snapshots.length >= JOURNAL_LIMIT) {
      throw new ProtocolError("LIMIT");
    }
    snapshots.push({
      capital: state.capital,
      turn: state.turn,
      initialized: state.initialized,
      totalRevenue: state.totalRevenue,
      totalCost: state.totalCost,
      employees: Object.fromEntries(
        Object.entries(state.employees).map(([key, value]) => [key, { ...value }])
      ),
    });
  }

  function rollback(steps) {
    if (snapshots.length === 0) {
      throw new ProtocolError("EMPTY");
    }
    if (steps > snapshots.length) {
      throw new ProtocolError("RANGE");
    }
    const index = snapshots.length - steps;
    const restored = snapshots[index];
    snapshots.splice(index, steps);
    return restored;
  }

  function clear() {
    snapshots.length = 0;
  }

  return { count, record, rollback, clear, limit: JOURNAL_LIMIT };
}

module.exports = { JOURNAL_LIMIT, createJournal };

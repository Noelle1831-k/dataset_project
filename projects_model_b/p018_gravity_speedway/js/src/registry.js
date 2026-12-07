/* Factory for the indexed racer repository. */
const { cloneRacer } = require("./domain");

function createRegistry() {
  const entities = new Map();
  let registrationSequence = 0;

  function add(racer) {
    entities.set(racer.racerId, racer);
    registrationSequence += 1;
  }

  function get(racerId) {
    return entities.get(racerId);
  }

  function count() {
    return entities.size;
  }

  function sortedAll() {
    const ids = Array.from(entities.keys()).sort();
    return ids.map((id) => entities.get(id));
  }

  function snapshot() {
    const copied = new Map();
    for (const [id, racer] of entities.entries()) {
      copied.set(id, cloneRacer(racer));
    }
    return copied;
  }

  function restore(state) {
    entities.clear();
    for (const [id, racer] of state.entries()) {
      entities.set(id, cloneRacer(racer));
    }
  }

  function statusCounts() {
    const totals = {};
    for (const racer of entities.values()) {
      totals[racer.status] = (totals[racer.status] || 0) + 1;
    }
    return totals;
  }

  return {
    add,
    get,
    count,
    sortedAll,
    snapshot,
    restore,
    statusCounts,
    getSequence: () => registrationSequence,
  };
}

module.exports = { createRegistry };

'use strict';

// Indexed repository and aggregate counters built as a module factory.
function createRegistry() {
  const vehicles = {};
  const results = [];

  return {
    add(car) {
      vehicles[car.id] = car;
    },
    get(id) {
      return vehicles[id] || null;
    },
    appendResult(row) {
      results.push(row);
    },
    count() {
      return Object.keys(vehicles).length;
    },
    attemptCount(id) {
      if (id === undefined) return results.length;
      return results.filter((row) => row.id === id).length;
    },
    statusCount(id, status) {
      let total = 0;
      for (const row of results) {
        if (row.id === id && row.status === status) total += 1;
      }
      return total;
    },
    snapshot() {
      const cars = {};
      for (const id of Object.keys(vehicles)) cars[id] = { ...vehicles[id] };
      return { vehicles: cars, results: results.slice() };
    },
    restore(state) {
      for (const key of Object.keys(vehicles)) delete vehicles[key];
      Object.assign(vehicles, state.vehicles);
      results.length = 0;
      results.push(...state.results);
    },
    classCount(klass) {
      let total = 0;
      for (const car of Object.values(vehicles)) {
        if (car.klass === klass) total += 1;
      }
      return total;
    },
    allResults() {
      return results;
    },
  };
}

module.exports = { createRegistry };

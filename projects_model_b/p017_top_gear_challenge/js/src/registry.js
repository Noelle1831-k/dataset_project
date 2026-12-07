"use strict";

const { createSession } = require("./domain");

function createRegistry() {
  const state = { session: null, cars: {}, order: [] };

  return {
    reset(track, laps, limit) {
      state.session = createSession(track, laps, limit);
      state.cars = {};
      state.order = [];
    },
    hasSession() {
      return state.session !== null;
    },
    getSession() {
      return state.session;
    },
    add(car) {
      state.cars[car.cid] = car;
      state.order.push(car.cid);
    },
    find(cid) {
      return state.cars[cid] || null;
    },
    count() {
      return state.order.length;
    },
    sortedCars() {
      const ids = state.order.slice();
      ids.sort((left, right) => (left < right ? -1 : (left > right ? 1 : 0)));
      return ids.map((cid) => state.cars[cid]);
    },
    movedCars() {
      return this.sortedCars().filter((car) => car.moves > 0);
    },
    totalMoves() {
      let total = 0;
      for (const cid of state.order) {
        total += state.cars[cid].moves;
      }
      return total;
    },
    countStatus(status) {
      let total = 0;
      for (const cid of state.order) {
        if (state.cars[cid].status === status) {
          total += 1;
        }
      }
      return total;
    },
  };
}

module.exports = { createRegistry };

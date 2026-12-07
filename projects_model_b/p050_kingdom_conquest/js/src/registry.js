"use strict";

const domain = require("./domain");

function createRegistry() {
  const registry = {
    state: domain.createState(),

    initialized() {
      return this.state.inited;
    },

    start(gold, food, wood, pop, land) {
      this.state = domain.newState(gold, food, wood, pop, land);
    },

    owns(tid) {
      return this.state.owned.includes(tid);
    },

    annex(tid, extraLand) {
      if (!this.state.owned.includes(tid)) this.state.owned.push(tid);
      this.state.land += extraLand;
    },

    troops() {
      return domain.troopTotal(this.state);
    },

    capacity() {
      return domain.armyCapacity(this.state);
    },

    buildingCount() {
      const s = this.state;
      return s.farm + s.market + s.lumber + s.barracks;
    },

    bump(counter, amount) {
      this.state[counter] += amount === undefined ? 1 : amount;
    },

    provinceRows() {
      return this.state.owned.map((tid) => domain.provinceOf(tid)).filter((row) => row !== null);
    },

    summary() {
      const s = this.state;
      return {
        turn: s.turn, gold: s.gold, food: s.food, wood: s.wood, pop: s.pop,
        land: s.land, troops: this.troops(), owned: s.owned.length,
        score: domain.scoreOf(s),
      };
    },
  };
  return registry;
}

module.exports = { createRegistry };

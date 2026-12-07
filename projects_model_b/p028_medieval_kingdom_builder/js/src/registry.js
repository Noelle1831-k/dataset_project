"use strict";

const { MAX_STRUCTURES, kindName } = require("./domain");

function createRegistry(kingdom) {
  return {
    kingdom,
    ready() {
      return kingdom.initialized;
    },
    count() {
      return kingdom.structures.length;
    },
    full() {
      return kingdom.structures.length >= MAX_STRUCTURES;
    },
    add(kind) {
      if (kingdom.structures.length >= MAX_STRUCTURES) {
        return null;
      }
      const item = { sid: kingdom.nextId, kind, level: 1 };
      kingdom.nextId += 1;
      kingdom.structures.push(item);
      return item;
    },
    find(sid) {
      for (let index = 0; index < kingdom.structures.length; index += 1) {
        if (kingdom.structures[index].sid === sid) {
          return kingdom.structures[index];
        }
      }
      return undefined;
    },
    levelSum(kind) {
      let total = 0;
      for (let index = 0; index < kingdom.structures.length; index += 1) {
        if (kingdom.structures[index].kind === kind) {
          total += kingdom.structures[index].level;
        }
      }
      return total;
    },
    affordable(cost) {
      return kingdom.gold >= cost[0] && kingdom.wood >= cost[1] && kingdom.stone >= cost[2];
    },
    pay(cost) {
      kingdom.gold -= cost[0];
      kingdom.wood -= cost[1];
      kingdom.stone -= cost[2];
    },
    labels() {
      return kingdom.structures.map((item) => kindName(item.kind));
    },
  };
}

module.exports = { createRegistry };

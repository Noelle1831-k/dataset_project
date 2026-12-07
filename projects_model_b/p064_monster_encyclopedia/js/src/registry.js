"use strict";
const { createMonster } = require("./domain");

function createRegistry() {
  let monsters = new Map();
  let earnedReward = 0;
  return {
    add(monster) {
      if (monsters.has(monster.id)) return false;
      monsters.set(monster.id, monster);
      return true;
    },
    get(id) {
      return monsters.get(id);
    },
    all() {
      return Array.from(monsters.values());
    },
    size() {
      return monsters.size;
    },
    rewardTotal() {
      return earnedReward;
    },
    award(amount) {
      earnedReward += amount;
    },
    defeatedCount() {
      return this.all().filter((monster) => monster.defeated === 1).length;
    },
    snapshot() {
      return this.all().sort((a, b) => a.id - b.id).map((m) =>
        [m.id, m.name, m.element, m.hp, m.atk, m.defense, m.reward, m.defeated]);
    },
    restore(rows) {
      monsters = new Map();
      earnedReward = 0;
      for (const row of rows) {
        const monster = createMonster(...row);
        monsters.set(monster.id, monster);
        earnedReward += monster.defeated ? monster.reward : 0;
      }
    }
  };
}

module.exports = { createRegistry };

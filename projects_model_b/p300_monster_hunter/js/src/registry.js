"use strict";

const { monsterCatalog } = require("./domain");

function createRegistry() {
  const monsters = new Map(monsterCatalog().map((monster) => [monster.id, monster]));
  const hunters = new Map();

  return {
    addHunter(hunter) {
      hunters.set(hunter.id, hunter);
      return hunter;
    },
    hasHunter(hunterId) {
      return hunters.has(hunterId);
    },
    getHunter(hunterId) {
      return hunters.get(hunterId);
    },
    getMonster(monsterId) {
      return monsters.get(monsterId);
    },
    allHunters() {
      return Array.from(hunters.values());
    },
    allMonsters() {
      return Array.from(monsters.values());
    },
    hunterCount() {
      return hunters.size;
    },
    totalScore() {
      return this.allHunters().reduce((total, hunter) => total + hunter.score, 0);
    },
    totalHunts() {
      return this.allHunters().reduce((total, hunter) => total + hunter.hunts, 0);
    },
  };
}

module.exports = { createRegistry };

"use strict";

const { countAlive, sortedEntities } = require("./store");
const { threatScore } = require("./ranking");

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function runStats(game) {
  if (!game.inited) {
    return ["ERR NO_INIT"];
  }
  const monsters = sortedEntities(game, "M", true);
  const treasures = countAlive(game, "T");
  let totalHp = 0;
  let totalAtk = 0;
  let threatTotal = 0;
  let maximumThreat = 0;
  const hps = [];
  for (const monster of monsters) {
    totalHp += monster.hp;
    totalAtk += monster.atk;
    const score = threatScore(monster);
    threatTotal += score;
    if (score > maximumThreat) {
      maximumThreat = score;
    }
    hps.push(monster.hp);
  }
  const averageHp = monsters.length > 0 ?
    Math.floor(totalHp / monsters.length) : 0;
  const stateLine = "STATE turn=" + game.turns + " hero_hp=" + game.heroHp +
    " hero_max=" + game.heroMax + " atk=" + game.heroAtk +
    " px=" + game.posX + " py=" + game.posY + " gold=" + game.gold +
    " kills=" + game.kills;
  const statsLine = "STATS monsters=" + monsters.length +
    " treasures=" + treasures + " total_hp=" + totalHp +
    " total_atk=" + totalAtk + " threat=" + threatTotal +
    " avg_hp=" + averageHp + " median_hp=" + medianOf(hps) +
    " max_threat=" + maximumThreat;
  return [stateLine, statsLine, "END STATS"];
}

module.exports = { medianOf, runStats };

"use strict";

const ranking = require("./ranking");

function median(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice();
  ordered.sort((left, right) => left - right);
  const count = ordered.length;
  const mid = Math.floor(count / 2);
  if (count % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function summarize(world) {
  let alive = 0;
  let totalHp = 0;
  for (let index = 0; index < world.fighters.length; index += 1) {
    const fighter = world.fighters[index];
    if (fighter.alive) {
      alive += 1;
    }
    totalHp += fighter.hp;
  }
  const total = world.fighters.length;
  const dead = total - alive;
  const mean = total > 0 ? Math.floor(totalHp / total) : 0;
  const heights = [];
  for (let index = 0; index < world.fighters.length; index += 1) {
    heights.push(world.fighters[index].hp);
  }
  const middle = median(heights);
  const topScore = ranking.bestScore(world);
  return "OK STATS " + alive + " " + dead + " " + totalHp + " " + mean + " " +
    middle + " " + topScore + " " + world.points + " " + world.unlocked.length;
}

module.exports = { median, summarize };

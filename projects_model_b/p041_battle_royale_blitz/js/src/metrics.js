"use strict";

const { playerStatus, playerScore, playerInZone } = require("./domain");

function playerLine(player, radius) {
  return `OK PLAYER id=${player.id} team=${player.team} weapon=${player.weapon} ` +
    `hp=${player.hp} armor=${player.armor} kills=${player.kills} deaths=${player.deaths} ` +
    `status=${playerStatus(player)} x=${player.x} y=${player.y} kits=${player.kits} ` +
    `score=${playerScore(player, radius)}`;
}

function computeMetrics(registry, tick, radius) {
  const players = registry.allSorted();
  const health = players.map((player) => player.hp).sort((left, right) => left - right);
  const count = players.length;
  let total = 0;
  for (const hp of health) total += hp;
  let averageX100 = 0;
  let median = 0;
  let p90 = 0;
  let outliers = 0;
  let topScore = 0;
  if (count) {
    averageX100 = Math.floor(total * 100 / count);
    median = count % 2 ? health[Math.floor(count / 2)] :
      Math.floor((health[count / 2 - 1] + health[count / 2]) / 2);
    p90 = health[Math.max(0, Math.floor((9 * count + 9) / 10) - 1)];
    outliers = health.filter((hp) => hp * 100 < averageX100).length;
    topScore = Math.max(...players.map((player) => playerScore(player, radius)));
  }
  return {
    players: count,
    alive: registry.alive().length,
    dead: registry.deadCount(),
    averageX100,
    median,
    p90,
    min: health.length ? health[0] : 0,
    max: health.length ? health[health.length - 1] : 0,
    outliers,
    kills: registry.totalKills(),
    inZone: players.filter((player) => playerInZone(player, radius)).length,
    topScore,
  };
}

function statsLine(registry, tick, radius) {
  const data = computeMetrics(registry, tick, radius);
  const average = `${Math.floor(data.averageX100 / 100)}.` +
    `${String(data.averageX100 % 100).padStart(2, "0")}`;
  return `OK STATS players=${data.players} alive=${data.alive} dead=${data.dead} ` +
    `avg_hp=${average} median_hp=${data.median} p90_hp=${data.p90} ` +
    `min_hp=${data.min} max_hp=${data.max} outliers=${data.outliers} ` +
    `kills=${data.kills} in_zone=${data.inZone} top_score=${data.topScore} ` +
    `tick=${tick} zone=${radius}`;
}

module.exports = { playerLine, computeMetrics, statsLine };

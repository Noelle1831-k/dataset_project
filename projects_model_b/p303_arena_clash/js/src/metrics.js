"use strict";

const { playerScore } = require("./domain");

function summarize(players) {
  const activeHp = [];
  for (const player of players) {
    if (player.status === "ACTIVE") {
      activeHp.push(player.hp);
    }
  }
  const total = activeHp.reduce((sum, hp) => sum + hp, 0);
  const meanHp = activeHp.length ? Math.floor(total / activeHp.length) : 0;
  const ordered = activeHp.slice().sort((left, right) => left - right);
  let medianHp = 0;
  if (ordered.length === 1) {
    medianHp = ordered[0];
  } else if (ordered.length > 1) {
    const middle = Math.floor(ordered.length / 2);
    if (ordered.length % 2 === 1) {
      medianHp = ordered[middle];
    } else {
      medianHp = Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
    }
  }
  let topScore = 0;
  for (const player of players) {
    const score = playerScore(player);
    if (score > topScore) {
      topScore = score;
    }
  }
  return { meanHp, medianHp, topScore };
}

function renderStats(engine) {
  const players = engine.registry.players;
  const summary = summarize(players);
  const active = engine.registry.activeCount();
  const down = engine.registry.downCount();
  const counters = engine.counters;
  return "STATS roster=" + String(players.length) +
    " active=" + String(active) +
    " down=" + String(down) +
    " mean_hp=" + String(summary.meanHp) +
    " median_hp=" + String(summary.medianHp) +
    " top_score=" + String(summary.topScore) +
    " registered=" + String(counters.total_registered) +
    " removed=" + String(counters.total_removed) +
    " strikes=" + String(counters.total_strikes) +
    " damage=" + String(counters.total_damage) +
    " kos=" + String(counters.knockouts) +
    " journal=" + String(engine.journal.historySize());
}

function renderRank(players, mode) {
  const lines = ["RANK count=" + String(players.length) + " sort=" + mode];
  let position = 1;
  for (const player of players) {
    lines.push(
      "#" + String(position) + " id=" + player.pid +
      " score=" + String(playerScore(player)) +
      " wins=" + String(player.wins) +
      " damage=" + String(player.damage) +
      " hp=" + String(player.hp) + " status=" + player.status,
    );
    position += 1;
  }
  return lines;
}

module.exports = { renderRank, renderStats, summarize };

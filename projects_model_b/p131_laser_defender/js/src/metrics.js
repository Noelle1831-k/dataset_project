"use strict";
// Statistical rollups and canonical report formatters.

const { isFragile, median, topThreat } = require("./search");

function accuracyBp(state) {
  return state.shots ? Math.floor((state.hits * 10000) / state.shots) : 0;
}

function formatState(state) {
  return `STATE sector=${state.sector} difficulty=${state.difficulty} tick=${state.tick} hull=${state.hull} ` +
    `barrier=${state.barrier} charges=${state.charges} laser=${state.laser} shield=${state.shieldLevel} ` +
    `score=${state.score} enemies=${state.enemies.length} game=${state.gameOver ? "DOWN" : "ACTIVE"}`;
}

function formatScore(state) {
  return `SCORE points=${state.score} kills=${state.kills} breaches=${state.breaches} ` +
    `shots=${state.shots} hits=${state.hits} accuracy_bp=${accuracyBp(state)}`;
}

function formatStats(state) {
  const values = state.enemies.map((item) => item.hp);
  const leaders = topThreat(state, 1);
  const top = leaders.length ? leaders[0] : null;
  const total = values.reduce((sum, value) => sum + value, 0);
  const pressure = state.enemies.reduce((sum, item) => sum + item.speed, 0);
  const fragile = state.enemies.filter(isFragile).length;
  return `STATS enemies=${values.length} avg_hp=${values.length ? Math.floor(total / values.length) : 0} ` +
    `median_hp=${median(values)} min_hp=${values.length ? Math.min(...values) : 0} ` +
    `max_hp=${values.length ? Math.max(...values) : 0} pressure=${pressure} fragile=${fragile} ` +
    `accuracy_bp=${accuracyBp(state)} top=${top ? top.ident : "-"} top_speed=${top ? top.speed : 0}`;
}

function formatLanes(rows) {
  return rows.map((row) => `LANE lane=${row[0]} enemies=${row[1]} nearest=${row[2]} pressure=${row[3]}`);
}

module.exports = { accuracyBp, formatState, formatScore, formatStats, formatLanes };

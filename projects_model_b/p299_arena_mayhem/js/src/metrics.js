"use strict";

const { ALIVE, DOWN, TEAMS } = require("./domain");

function percentile(values, pct) {
  if (values.length === 0) return 0;
  const index = Math.floor((pct * (values.length - 1)) / 100);
  return values[index];
}

function evaluateMetrics(registry) {
  function compute() {
    const players = registry.allPlayers();
    const scores = players.map((player) => player.score).sort((left, right) => left - right);
    const count = players.length;
    const total = scores.reduce((sum, value) => sum + value, 0);
    const average = count === 0 ? 0 : Math.floor(total / count);
    let outliers = 0;
    if (average > 0) {
      for (const score of scores) {
        if (score > average * 2) outliers += 1;
      }
    }
    let alive = 0;
    let down = 0;
    let red = 0;
    let blue = 0;
    for (const player of players) {
      if (player.status === ALIVE) alive += 1;
      if (player.status === DOWN) down += 1;
      if (player.team === TEAMS[0]) red += 1;
      if (player.team === TEAMS[1]) blue += 1;
    }
    return {
      players: count,
      alive,
      down,
      red,
      blue,
      total,
      avg: average,
      median: percentile(scores, 50),
      p25: percentile(scores, 25),
      p75: percentile(scores, 75),
      max: scores.length === 0 ? 0 : scores[scores.length - 1],
      min: scores.length === 0 ? 0 : scores[0],
      outliers,
    };
  }

  function report(tick) {
    const data = compute();
    return `REPORT players=${data.players} alive=${data.alive} down=${data.down} ` +
      `red=${data.red} blue=${data.blue} tick=${tick} total_score=${data.total} ` +
      `avg_score=${data.avg} median=${data.median} p25=${data.p25} ` +
      `p75=${data.p75} max=${data.max} min=${data.min} outliers=${data.outliers}`;
  }

  return { compute, report };
}

module.exports = { evaluateMetrics, percentile };

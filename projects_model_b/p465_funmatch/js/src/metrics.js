"use strict";

function evaluateMetrics(players) {
  const count = players.length;
  if (count === 0) {
    return { count: 0, avg: 0, median: 0, p90: 0, outliers: 0 };
  }
  const values = players.map((player) => player.bestScore)
    .sort((left, right) => left - right);
  let total = 0;
  for (const value of values) {
    total += value;
  }
  const avg = Math.floor(total / count);
  const median = values[Math.floor((count - 1) / 2)];
  const p90 = values[Math.floor((9 * count - 1) / 10)];
  const threshold = avg > 0 ? avg * 2 : 0;
  let outliers = 0;
  for (const value of values) {
    if (value > threshold) {
      outliers += 1;
    }
  }
  return { count, avg, median, p90, outliers };
}

function renderFilter(players) {
  const stats = evaluateMetrics(players);
  const lines = [
    `COUNT ${stats.count}`,
    `AVG ${stats.avg}`,
    `MEDIAN ${stats.median}`,
    `P90 ${stats.p90}`,
    `OUTLIERS ${stats.outliers}`,
  ];
  for (const player of players) {
    lines.push(`ROW name=${player.name} theme=${player.theme} ` +
      `difficulty=${player.difficulty} best=${player.bestScore} games=${player.games}`);
  }
  return lines.join("\n");
}

function renderLeaderboard(ranked) {
  const lines = [`TOP ${ranked.length}`];
  let index = 1;
  for (const player of ranked) {
    lines.push(`RANK ${index} name=${player.name} score=${player.bestScore} ` +
      `games=${player.games}`);
    index += 1;
  }
  return lines.join("\n");
}

module.exports = { evaluateMetrics, renderFilter, renderLeaderboard };

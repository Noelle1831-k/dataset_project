"use strict";

function summarize(players) {
  const count = players.length;
  if (count === 0) {
    return { count: 0, salary: 0, sessions: 0, avg: 0, median: 0, max: 0 };
  }
  const ratings = players.map((player) => player.rating).sort((a, b) => a - b);
  const salary = players.reduce((total, player) => total + player.salary, 0);
  const sessions = players.reduce((total, player) => total + player.sessions, 0);
  const total = ratings.reduce((acc, value) => acc + value, 0);
  const middle = Math.floor(count / 2);
  const median = count % 2 === 1
    ? ratings[middle]
    : Math.floor((ratings[middle - 1] + ratings[middle]) / 2);
  return {
    count, salary, sessions, avg: Math.floor(total / count),
    median, max: ratings[ratings.length - 1],
  };
}

function renderReport(players, ranked, budget, scope) {
  const values = summarize(players);
  const top = ranked.length > 0 ? ranked.join(",") : "-";
  return `REPORT scope=${scope} count=${values.count} salary=${values.salary} sessions=${values.sessions} avg=${values.avg} median=${values.median} max=${values.max} budget=${budget} top=${top}`;
}

module.exports = { summarize, renderReport };

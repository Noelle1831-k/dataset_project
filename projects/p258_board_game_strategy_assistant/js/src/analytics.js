const { bestPlayer, sortPlayers } = require("./ranking");

function integerAverage(total, count) {
  if (count === 0) {
    return 0;
  }
  return Math.trunc(total / count);
}

function computeStats(state) {
  const players = state.playerList();
  const scores = players.map((player) => player.score).sort((a, b) => a - b);
  const total = scores.reduce((sum, score) => sum + score, 0);
  const count = players.length;
  let leader = 0;
  let best = 0;
  if (count > 0) {
    const winner = bestPlayer(players);
    leader = winner.pid;
    best = winner.score;
  }
  let median = 0;
  if (count > 0) {
    median = scores[Math.floor((count - 1) / 2)];
  }
  let completed = 0;
  let energy = 0;
  for (const player of players) {
    if (player.score >= state.target) {
      completed += 1;
    }
    energy += player.energy;
  }
  return {
    count, target: state.target, leader, best, sum: total,
    avg: integerAverage(total, count), median, energy, completed,
  };
}

function formatStats(stats) {
  return "STATS " + stats.count + " " + stats.target + " " + stats.leader +
    " " + stats.best + " " + stats.sum + " " + stats.avg + " " +
    stats.median + " " + stats.energy + " " + stats.completed;
}

module.exports = { integerAverage, computeStats, formatStats, sortPlayers };

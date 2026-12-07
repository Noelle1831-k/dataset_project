const { bestPlayer } = require("./ranking");

function medianRemaining(state) {
  const values = state.players.map((player) => player.remaining).slice();
  values.sort((left, right) => left - right);
  const count = values.length;
  if (count === 0) {
    return 0;
  }
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function formatStats(state) {
  let totalRemaining = 0;
  let totalUsed = 0;
  let lowCount = 0;
  let maximum = 0;
  let minimum = 0;
  for (let index = 0; index < state.players.length; index += 1) {
    const player = state.players[index];
    totalRemaining += player.remaining;
    totalUsed += player.used;
    if (player.remaining <= state.alertMs) {
      lowCount += 1;
    }
    if (index === 0 || player.remaining > maximum) {
      maximum = player.remaining;
    }
    if (index === 0 || player.remaining < minimum) {
      minimum = player.remaining;
    }
  }
  const meanRemaining = Math.floor(totalRemaining / state.count);
  const leader = bestPlayer(state);
  return [
    "STATS",
    totalRemaining,
    totalUsed,
    meanRemaining,
    medianRemaining(state),
    maximum,
    minimum,
    lowCount,
    leader,
  ].join(" ");
}

module.exports = { medianRemaining, formatStats };

const { failure } = require("./parser");

function computeStats(state) {
  const players = state.players;
  const totalPlayers = players.length;
  let totalSkill = 0;
  let totalPotential = 0;
  for (const player of players) {
    totalSkill += player.skill;
    totalPotential += player.potential;
  }
  let averageSkill = 0;
  let averagePotential = 0;
  if (totalPlayers > 0) {
    averageSkill = Math.floor(totalSkill / totalPlayers);
    averagePotential = Math.floor(totalPotential / totalPlayers);
  }
  let signedCost = 0;
  for (const player of state.signedPlayers()) {
    signedCost += player.cost;
  }
  const roleTotals = state.roleTotals();
  let topRole = "-";
  let bestValue = null;
  for (const role of Object.keys(roleTotals)) {
    const value = roleTotals[role];
    if (bestValue === null || value > bestValue) {
      bestValue = value;
      topRole = role;
    } else if (value === bestValue && role < topRole) {
      topRole = role;
    }
  }
  return {
    unsigned: state.unsigned().length,
    signed: state.signedPlayers().length,
    budget: state.budget,
    avgSkill: averageSkill,
    avgPotential: averagePotential,
    signedCost,
    topRole,
  };
}

function formatStats(stats) {
  return "STATS " + stats.unsigned + " " + stats.signed + " " +
    stats.budget + " " + stats.avgSkill + " " + stats.avgPotential + " " +
    stats.signedCost + " " + stats.topRole;
}

function handleStats(state, parts) {
  if (!state.initialized) {
    return failure("NO_INIT");
  }
  if (parts.length !== 1) {
    return failure("BAD_ARGS");
  }
  return [formatStats(computeStats(state))];
}

module.exports = { computeStats, formatStats, handleStats };

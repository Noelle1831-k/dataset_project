"use strict";

function orderPlayers(players, metric) {
  return [...players].sort((left, right) => {
    const scoreDiff = right.metrics[metric] - left.metrics[metric];
    if (scoreDiff !== 0) {
      return scoreDiff;
    }
    if (left.name < right.name) {
      return -1;
    }
    if (left.name > right.name) {
      return 1;
    }
    return 0;
  });
}

function filterPlayers(registry, metric, minimum, sport, limit) {
  const matches = registry.allPlayers().filter((player) => (
    player.metrics[metric] >= minimum && (sport === "*" || player.sport === sport)
  ));
  return { players: orderPlayers(matches, metric).slice(0, limit), matched: matches.length };
}

function leaderboard(registry, metric, top) {
  const ordered = orderPlayers(registry.allPlayers(), metric);
  return { players: ordered.slice(0, top), available: ordered.length };
}

function entryText(players, metric) {
  if (players.length === 0) {
    return "-";
  }
  return players.map((player) => `${player.name}:${player.metrics[metric]}`).join(",");
}

module.exports = { orderPlayers, filterPlayers, leaderboard, entryText };

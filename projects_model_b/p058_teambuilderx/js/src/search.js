"use strict";

function playerMatches(player, sport = null, minRating = null) {
  if (sport !== null && player.sport !== sport) return false;
  if (minRating !== null && player.rating < minRating) return false;
  return true;
}

function filterSport(players, sport) {
  return players.filter((player) => playerMatches(player, sport));
}

function rankTop(players, limit) {
  const ordered = players.slice().sort((left, right) => {
    if (left.rating !== right.rating) return right.rating - left.rating;
    if (left.sessions !== right.sessions) return right.sessions - left.sessions;
    if (left.ident < right.ident) return -1;
    if (left.ident > right.ident) return 1;
    return 0;
  });
  if (limit <= 0) return [];
  return ordered.slice(0, limit);
}

function topIds(players, limit) {
  return rankTop(players, limit).map((player) => player.ident);
}

module.exports = { playerMatches, filterSport, rankTop, topIds };

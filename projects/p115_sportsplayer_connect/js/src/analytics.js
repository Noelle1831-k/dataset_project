"use strict";

const query = require("./query");


function skillMean(players) {
  if (players.length === 0) {
    return 0;
  }
  let total = 0;
  for (let i = 0; i < players.length; i += 1) {
    total += players[i].skill;
  }
  return Math.floor(total / players.length);
}


function skillMedian(players) {
  if (players.length === 0) {
    return 0;
  }
  const values = players.map((player) => player.skill);
  values.sort((a, b) => a - b);
  return values[Math.floor((values.length - 1) / 2)];
}


function topSport(players) {
  const counts = new Map();
  for (let i = 0; i < players.length; i += 1) {
    const sport = players[i].sport;
    const seen = counts.get(sport);
    counts.set(sport, seen === undefined ? 1 : seen + 1);
  }
  let best = "-";
  let bestCount = 0;
  const keys = Array.from(counts.keys());
  keys.sort();
  for (let i = 0; i < keys.length; i += 1) {
    const value = counts.get(keys[i]);
    if (value > bestCount) {
      best = keys[i];
      bestCount = value;
    }
  }
  return { sport: best, count: bestCount };
}


function sessionMinutes(store) {
  let minutes = 0;
  for (let i = 0; i < store.sessions.length; i += 1) {
    minutes += store.sessions[i].duration();
  }
  return minutes;
}


function statsLines(store) {
  const players = store.players;
  const leader = topSport(players);
  return [
    "PLAYERS " + players.length,
    "SESSIONS " + store.sessions.length,
    "MINUTES " + sessionMinutes(store),
    "AVG_SKILL " + skillMean(players),
    "MEDIAN_SKILL " + skillMedian(players),
    "PAIRS " + query.compatiblePairCount(store),
    "TOP_SPORT " + leader.sport + " " + leader.count,
    "ACTIVE " + query.playersWithGames(store),
  ];
}


function findLines(rows) {
  const lines = ["FIND " + rows.length];
  let rank = 1;
  for (let i = 0; i < rows.length; i += 1) {
    const row = rows[i];
    lines.push(rank + " " + row.pid + " " + row.score + " " + row.overlap + " " + row.gap);
    rank += 1;
  }
  return lines.join("\n");
}


module.exports = { skillMean, skillMedian, topSport, sessionMinutes, statsLines, findLines };

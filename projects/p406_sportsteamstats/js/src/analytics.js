"use strict";

const ranking = require("./ranking");

function meanOf(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice();
  ordered.sort((a, b) => a - b);
  const n = ordered.length;
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function collect(app, team) {
  const rows = [];
  const all = app.store.allGames();
  for (let i = 0; i < all.length; i += 1) {
    if (team !== null && team !== undefined && all[i].team !== team) {
      continue;
    }
    rows.push(all[i]);
  }
  return rows;
}

function aggregate(rows) {
  let count = 0;
  let goals = 0;
  let assists = 0;
  let shots = 0;
  let poss = 0;
  let points = 0;
  for (let i = 0; i < rows.length; i += 1) {
    const game = rows[i];
    count += 1;
    goals += game.goals;
    assists += game.assists;
    shots += game.shots;
    poss += game.possession;
    points += game.points();
  }
  return {
    games: count,
    goals: goals,
    assists: assists,
    shots: shots,
    poss: meanOf(poss, count),
    points: points,
    median: medianOf(rows.map((game) => game.goals)),
  };
}

function bestTeam(rows) {
  if (rows.length === 0) {
    return "-";
  }
  const totals = {};
  for (let i = 0; i < rows.length; i += 1) {
    const game = rows[i];
    const current = totals[game.team] === undefined ? 0 : totals[game.team];
    totals[game.team] = current + game.points();
  }
  let chosen = null;
  let value = -1;
  const names = Object.keys(totals).sort();
  for (let i = 0; i < names.length; i += 1) {
    if (totals[names[i]] > value) {
      value = totals[names[i]];
      chosen = names[i];
    }
  }
  return chosen === null ? "-" : chosen;
}

function formatStats(rows, label) {
  const stats = aggregate(rows);
  const scope = label === null || label === undefined ? "*" : label;
  return "STATS scope=" + scope + " games=" + stats.games +
    " goals=" + stats.goals + " assists=" + stats.assists +
    " shots=" + stats.shots + " poss=" + stats.poss +
    " points=" + stats.points + " median=" + stats.median +
    " best=" + bestTeam(rows);
}

function formatRank(pos, game) {
  return "RANK " + pos + " " + game.gid + " " + game.team + " " +
    game.goals + " " + game.points();
}

function formatGame(game) {
  return "GAME " + game.gid + " " + game.team + " " + game.goals + " " +
    game.assists + " " + game.shots + " " + game.possession + " " +
    game.points();
}

function improvement(rows) {
  if (rows.length < 2) {
    return 0;
  }
  return rows[rows.length - 1].goals - rows[rows.length - 2].goals;
}

function reportLines(app, team) {
  const rows = collect(app, team);
  const stats = aggregate(rows);
  return [
    formatStats(rows, team),
    "REPORT games=" + stats.games + " points=" + stats.points +
      " leader=" + ranking.leader(app),
  ];
}

module.exports = { meanOf, medianOf, collect, aggregate, bestTeam, formatStats, formatRank, formatGame, improvement, reportLines };

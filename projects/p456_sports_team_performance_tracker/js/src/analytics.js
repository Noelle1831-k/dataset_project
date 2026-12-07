"use strict";

const parser = require("./parser");
const query = require("./query");

const RATING_GOAL = 300;
const RATING_ASSIST = 200;
const RATING_SHOT = 50;

function aggregate(st, tid) {
  const games = st.gamesOf(tid);
  const count = games.length;
  let totalGoals = 0;
  let totalAssists = 0;
  let totalShots = 0;
  let totalPoss = 0;
  for (let i = 0; i < games.length; i += 1) {
    totalGoals += games[i].goals;
    totalAssists += games[i].assists;
    totalShots += games[i].shots;
    totalPoss += games[i].poss;
  }
  if (count === 0) {
    return { games: 0, goals: 0, assists: 0, shots: 0, meanPoss: 0, rating: 0, best: "-" };
  }
  const meanGoals = Math.floor(totalGoals / count);
  const meanAssists = Math.floor(totalAssists / count);
  const meanShots = Math.floor(totalShots / count);
  const meanPoss = Math.floor(totalPoss / count);
  let rating = meanGoals * RATING_GOAL + meanAssists * RATING_ASSIST;
  rating += meanShots * RATING_SHOT + Math.floor(meanPoss / 100);
  let best = null;
  const ordered = query.sortByGid(games);
  for (let i = 0; i < ordered.length; i += 1) {
    const game = ordered[i];
    if (best === null) {
      best = game;
      continue;
    }
    const left = [game.goals, game.assists, game.shots, game.poss];
    const right = [best.goals, best.assists, best.shots, best.poss];
    let greater = false;
    for (let key = 0; key < 4; key += 1) {
      if (left[key] > right[key]) {
        greater = true;
        break;
      }
      if (left[key] < right[key]) {
        break;
      }
    }
    if (greater) {
      best = game;
    }
  }
  return {
    games: count,
    goals: totalGoals,
    assists: totalAssists,
    shots: totalShots,
    meanPoss,
    rating,
    best: best !== null ? best.gid : "-",
  };
}

function statsLine(tid, agg) {
  let line = "STATS " + tid + " games=" + String(agg.games);
  line += " goals=" + String(agg.goals) + " assists=" + String(agg.assists);
  line += " shots=" + String(agg.shots) + " poss=" + String(agg.meanPoss);
  line += " rating=" + String(agg.rating) + " best=" + agg.best;
  return line;
}

function verdict(left, right) {
  if (left.rating > right.rating) {
    return "A";
  }
  if (left.rating < right.rating) {
    return "B";
  }
  if (left.goals > right.goals) {
    return "A";
  }
  if (left.goals < right.goals) {
    return "B";
  }
  if (left.meanPoss > right.meanPoss) {
    return "A";
  }
  if (left.meanPoss < right.meanPoss) {
    return "B";
  }
  return "TIE";
}

function cmdStats(st, args) {
  if (args.length !== 1 && args.length !== 2) {
    return ["ERR USAGE"];
  }
  for (let i = 0; i < args.length; i += 1) {
    if (!parser.validId(args[i])) {
      return ["ERR BAD_ID"];
    }
  }
  for (let i = 0; i < args.length; i += 1) {
    if (st.findTeam(args[i]) === null) {
      return ["ERR NO_TEAM"];
    }
  }
  const left = aggregate(st, args[0]);
  const lines = [statsLine(args[0], left)];
  if (args.length === 1) {
    return lines;
  }
  const right = aggregate(st, args[1]);
  lines.push(statsLine(args[1], right));
  let line = "CMP " + args[0] + " " + args[1];
  line += " rating_diff=" + String(left.rating - right.rating);
  line += " goals_diff=" + String(left.goals - right.goals);
  line += " poss_diff=" + String(left.meanPoss - right.meanPoss);
  line += " verdict=" + verdict(left, right);
  lines.push(line);
  return lines;
}

module.exports = { aggregate, cmdStats, statsLine, verdict };

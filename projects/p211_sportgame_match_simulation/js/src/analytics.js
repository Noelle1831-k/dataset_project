"use strict";

const ranking = require("./ranking");

function playerPoints(state) {
  const values = [];
  for (let index = 0; index < state.players.length; index += 1) {
    values.push(state.players[index].points);
  }
  return values;
}

function meanOf(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (let index = 0; index < values.length; index += 1) {
    total += values[index];
  }
  return Math.floor(total / values.length);
}

function lowerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice();
  ordered.sort(function (left, right) { return left - right; });
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function marginOf(state) {
  const diff = state.score.HOME - state.score.AWAY;
  if (diff < 0) {
    return -diff;
  }
  return diff;
}

function leaderOf(state) {
  if (state.score.HOME > state.score.AWAY) {
    return "HOME";
  }
  if (state.score.AWAY > state.score.HOME) {
    return "AWAY";
  }
  return "TIE";
}

function bestScorer(state) {
  const ordered = ranking.rankedPlayers(state.players);
  if (ordered.length === 0) {
    return "NONE";
  }
  return ordered[0].name;
}

function statsCommand(state, args) {
  if (!state.ready) {
    return ["ERR NOINIT"];
  }
  if (args.length !== 0) {
    return ["ERR ARGS"];
  }
  const total = state.score.HOME + state.score.AWAY;
  const values = playerPoints(state);
  const line = "STATS ticks=" + state.tick +
    " home=" + state.score.HOME + " away=" + state.score.AWAY +
    " margin=" + marginOf(state) + " leader=" + leaderOf(state) +
    " total=" + total + " mean=" + meanOf(values) +
    " median=" + lowerMedian(values) + " best=" + bestScorer(state);
  return [line];
}

module.exports = { playerPoints, meanOf, lowerMedian, marginOf, leaderOf, bestScorer, statsCommand };

"use strict";

const parser = require("./parser");
const query = require("./query");

function compositeOf(entry) {
  const den = entry.minutes > 0 ? entry.minutes : 1;
  const pace = Math.floor((entry.score * 600) / den);
  return entry.score * 100 + entry.stat * 10 + pace;
}

function compareEntries(left, right) {
  const leftComp = compositeOf(left);
  const rightComp = compositeOf(right);
  if (leftComp !== rightComp) {
    return rightComp - leftComp;
  }
  if (left.minutes !== right.minutes) {
    return left.minutes - right.minutes;
  }
  return left.sid - right.sid;
}

function sortCandidates(candidates) {
  return candidates.slice().sort(compareEntries);
}

function parseRankArgs(tokens) {
  let game = null;
  let rankK = 0;
  if (tokens.length === 3) {
    rankK = parser.parseBounded(tokens[2], parser.MIN_RANK, parser.MAX_RANK);
  } else if (tokens.length === 4) {
    game = parser.parseWord(tokens[2], "ERR GAME", 12, true);
    rankK = parser.parseBounded(tokens[3], parser.MIN_RANK, parser.MAX_RANK);
  } else {
    throw new parser.CommandError("ERR SYNTAX");
  }
  return { game, rankK };
}

function rankCommand(tracker, tokens) {
  const sport = parser.parseWord(tokens[1], "ERR SPORT", 12, false);
  const args = parseRankArgs(tokens);
  const game = args.game;
  const rankK = args.rankK;

  const candidates = query.selectGame(tracker, sport, game);
  const ordered = sortCandidates(candidates);
  const shown = rankK > ordered.length ? ordered.length : rankK;
  const label = game === null ? "*" : game;

  const lines = ["RANK " + sport + " " + label + " k=" + rankK + " n=" + shown];
  let pos = 0;
  while (pos < shown) {
    const entry = ordered[pos];
    lines.push((pos + 1) + " " + entry.sid + " " + entry.game + " " +
      compositeOf(entry));
    pos += 1;
  }
  return lines;
}

module.exports = { compositeOf, compareEntries, sortCandidates, rankCommand };

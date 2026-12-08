"use strict";

// Predicate filtering, range scanning, multi-key sorting and top-K ranking.

const domain = require("./domain");
const lexer = require("./lexer");

const FILTER_KEYS = ["mode", "status", "route", "min_score", "max_score"];
const FILTER_MIN_PAIRS = 1;
const FILTER_MAX_PAIRS = 3;
const RANK_MIN = 1;
const RANK_MAX = 200;

function parseFilter(tokens) {
  const pairs = lexer.decodePairs(tokens, FILTER_KEYS, FILTER_MIN_PAIRS, FILTER_MAX_PAIRS);
  const criteria = {};
  for (const key of Object.keys(pairs)) {
    const value = pairs[key];
    if (key === "mode") {
      if (!domain.MODES.includes(value)) throw new lexer.LexError(lexer.ERR_BADARG, value);
      criteria.mode = value;
    } else if (key === "status") {
      if (!domain.STATUSES.includes(value)) throw new lexer.LexError(lexer.ERR_BADARG, value);
      criteria.status = value;
    } else if (key === "route") {
      criteria.route = lexer.decodeWord(value, 1, 16);
    } else {
      criteria[key] = lexer.decodeInt(value, 0, domain.SCORE_BASE);
    }
  }
  return criteria;
}

function matches(vehicle, criteria) {
  if (criteria.mode !== undefined && vehicle.mode !== criteria.mode) return false;
  if (criteria.route !== undefined && vehicle.route !== criteria.route) return false;
  const score = domain.scoreOf(vehicle);
  if (criteria.min_score !== undefined && score < criteria.min_score) return false;
  if (criteria.max_score !== undefined && score > criteria.max_score) return false;
  if (criteria.status !== undefined && domain.statusOf(vehicle) !== criteria.status) return false;
  return true;
}

function rankCompare(a, b) {
  const scoreA = domain.scoreOf(a);
  const scoreB = domain.scoreOf(b);
  if (scoreA !== scoreB) return scoreB - scoreA;
  if (a.delaySec !== b.delaySec) return a.delaySec - b.delaySec;
  if (a.vid < b.vid) return -1;
  if (a.vid > b.vid) return 1;
  return 0;
}

function renderFilter(repo, tokens) {
  const criteria = parseFilter(tokens);
  const hits = repo.records().filter((vehicle) => matches(vehicle, criteria));
  const lines = ["MATCH " + hits.length];
  for (const vehicle of hits) {
    lines.push(vehicle.vid + " " + vehicle.mode + " " + vehicle.route + " " +
      domain.statusOf(vehicle) + " " + domain.scoreOf(vehicle));
  }
  return lines;
}

function renderLeaderboard(repo, tokens) {
  if (tokens.length !== 1) throw new lexer.LexError(lexer.ERR_SYNTAX, "LEADERBOARD");
  const limit = lexer.decodeInt(tokens[0], RANK_MIN, RANK_MAX);
  if (repo.size() === 0) throw new lexer.LexError(lexer.ERR_EMPTY, "registry");
  const ordered = repo.records().slice().sort(rankCompare);
  const lines = [];
  let shown = 0;
  while (shown < ordered.length && shown < limit) {
    const vehicle = ordered[shown];
    shown += 1;
    lines.push("RANK " + shown + " " + vehicle.vid + " " + vehicle.mode + " " +
      domain.scoreOf(vehicle));
  }
  return lines;
}

module.exports = {
  FILTER_KEYS, RANK_MIN, RANK_MAX,
  parseFilter, matches, rankCompare, renderFilter, renderLeaderboard,
};

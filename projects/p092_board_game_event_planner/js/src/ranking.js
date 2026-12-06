"use strict";

const parser = require("./parser");
const store = require("./store");

const MAX_K = 10;

function avgTierMilli(state, eid) {
  const rows = store.partyOf(state, eid);
  if (rows.length === 0) {
    return 0;
  }
  let total = 0;
  for (let i = 0; i < rows.length; i += 1) {
    total += state.players[rows[i].pid].tier;
  }
  return Math.floor(total * 1000 / rows.length);
}

function scoreGame(event, game, party, avgMilli) {
  let fit = 100 - Math.abs(2 * party - (game.minp + game.maxp));
  if (fit < 0) {
    fit = 0;
  }
  const target = Math.floor((avgMilli * 2 + 500) / 1000);
  let cx = 50 - 5 * Math.abs(game.complexity - target);
  if (cx < 0) {
    cx = 0;
  }
  const dur = Math.floor((event.minutes - game.minutes) * 100 / event.minutes);
  return fit * 3 + cx * 2 + dur;
}

function candidates(state, event, party) {
  const rows = [];
  const keys = Object.keys(state.games);
  for (let i = 0; i < keys.length; i += 1) {
    const game = state.games[keys[i]];
    if (party < game.minp || party > game.maxp) {
      continue;
    }
    if (game.minutes > event.minutes) {
      continue;
    }
    rows.push(game);
  }
  return rows;
}

function cmdRecommend(state, tokens) {
  if (tokens.length !== 2 && tokens.length !== 3) {
    return { ok: false, lines: ["ERR BAD_ARGS"] };
  }
  const eid = tokens[1];
  let k = 3;
  if (tokens.length === 3) {
    k = parser.parseInteger(tokens[2], 1, MAX_K);
    if (k === null) {
      return { ok: false, lines: ["ERR BAD_ARGS"] };
    }
  }
  const event = store.findEvent(state, eid);
  if (event === null) {
    return { ok: false, lines: ["ERR NO_EVENT"] };
  }
  const party = store.partyOf(state, eid).length;
  if (party === 0) {
    return { ok: false, lines: ["ERR NO_ATTENDEES"] };
  }
  const avgMilli = avgTierMilli(state, eid);
  const pool = candidates(state, event, party);
  pool.sort(function compare(left, right) {
    const ls = scoreGame(event, left, party, avgMilli);
    const rs = scoreGame(event, right, party, avgMilli);
    if (ls !== rs) {
      return rs - ls;
    }
    if (left.minutes !== right.minutes) {
      return left.minutes - right.minutes;
    }
    return parser.compareIds(left.id, right.id);
  });
  const picked = pool.slice(0, k);
  const lines = [
    "REC " + eid + " n=" + picked.length + " party=" + party,
  ];
  for (let i = 0; i < picked.length; i += 1) {
    const game = picked[i];
    lines.push("G " + game.id + " " + scoreGame(event, game, party, avgMilli) +
      " " + game.minutes + " " + game.title);
  }
  return { ok: true, lines };
}

module.exports = { avgTierMilli, scoreGame, candidates, cmdRecommend };

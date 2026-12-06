"use strict";

const DEPTH_LIMIT = 2000;

function clonePlayers(players) {
  const out = {};
  for (const pid of Object.keys(players)) {
    const p = players[pid];
    out[pid] = { id: p.id, x: p.x, y: p.y, hp: p.hp, kills: p.kills,
      weapon: p.weapon, vest: p.vest, squad: p.squad };
  }
  return out;
}

function snapshot(a) {
  return { players: clonePlayers(a.players), zw: a.zw, zh: a.zh,
    kills: a.kills, turns: a.turns };
}

function record(a) {
  a.hist.push(snapshot(a));
  a.turns += 1;
  while (a.hist.length > DEPTH_LIMIT) {
    a.hist.shift();
  }
  return a.hist.length;
}

function depth(a) {
  return a.hist.length;
}

function undo(a, args) {
  if (args.length > 1) {
    return "ERR BAD_ARGS";
  }
  if (a === null || a === undefined) {
    return "ERR NO_INIT";
  }
  let k = 1;
  if (args.length === 1) {
    const tok = args[0];
    let body = tok;
    if (body.length > 0 && (body[0] === "-" || body[0] === "+")) {
      body = body.slice(1);
    }
    if (!body) {
      return "ERR BAD_ARGS";
    }
    for (const ch of body) {
      if (ch < "0" || ch > "9") {
        return "ERR BAD_ARGS";
      }
    }
    k = Number(tok);
    if (!Number.isSafeInteger(k)) {
      return "ERR BAD_ARGS";
    }
  }
  if (k < 0) {
    return "ERR BAD_ARGS";
  }
  let actual = k;
  if (actual > a.hist.length) {
    actual = a.hist.length;
  }
  if (actual > 0) {
    const target = a.hist[a.hist.length - actual];
    a.players = clonePlayers(target.players);
    a.zw = target.zw;
    a.zh = target.zh;
    a.kills = target.kills;
    a.turns = target.turns;
    a.hist.splice(a.hist.length - actual, actual);
  }
  return "OK UNDO " + String(actual);
}

module.exports = { clonePlayers, snapshot, record, depth, undo, DEPTH_LIMIT };

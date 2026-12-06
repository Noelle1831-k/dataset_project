"use strict";

const parser = require("./parser");
const store = require("./store");

function orderedRoster(state, eid) {
  const rows = store.partyOf(state, eid);
  rows.sort(function compare(left, right) {
    const lt = state.players[left.pid].tier;
    const rt = state.players[right.pid].tier;
    if (lt !== rt) {
      return rt - lt;
    }
    return parser.compareIds(left.pid, right.pid);
  });
  return rows;
}

function cmdQuery(state, tokens) {
  if (tokens.length !== 2) {
    return { ok: false, lines: ["ERR BAD_ARGS"] };
  }
  const eid = tokens[1];
  const event = store.findEvent(state, eid);
  if (event === null) {
    return { ok: false, lines: ["ERR NO_EVENT"] };
  }
  const rows = orderedRoster(state, eid);
  const lines = [
    "ROSTER " + eid + " count=" + rows.length + " cap=" + event.capacity,
  ];
  for (let i = 0; i < rows.length; i += 1) {
    const player = state.players[rows[i].pid];
    lines.push("P " + player.id + " " + player.name + " " + player.tier +
      " " + rows[i].pref);
  }
  return { ok: true, lines };
}

function topEvent(state) {
  let bestId = null;
  let bestCount = -1;
  const keys = Object.keys(state.events);
  for (let i = 0; i < keys.length; i += 1) {
    const eid = keys[i];
    const count = store.partyOf(state, eid).length;
    if (count > bestCount || (count === bestCount && bestId !== null && eid < bestId)) {
      bestId = eid;
      bestCount = count;
    }
  }
  if (bestId === null) {
    return { id: "-", count: 0 };
  }
  return { id: bestId, count: bestCount };
}

module.exports = { cmdQuery, orderedRoster, topEvent };

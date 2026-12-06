"use strict";

const history = require("./history");
const store = require("./store");
const query = require("./query");

const TIER_ORDER = ["NOVICE", "CASUAL", "REGULAR", "VETERAN", "EXPERT"];

function tierSpread(state, eid) {
  const bucket = [0, 0, 0, 0, 0];
  const rows = store.partyOf(state, eid);
  for (let i = 0; i < rows.length; i += 1) {
    const tier = state.players[rows[i].pid].tier;
    bucket[tier - 1] += 1;
  }
  const parts = [];
  for (let i = 0; i < bucket.length; i += 1) {
    parts.push(TIER_ORDER[i] + ":" + bucket[i]);
  }
  return parts.join(",");
}

function cmdStats(state, hist) {
  const attendees = state.attendees.length;
  const events = Object.keys(state.events).length;
  let mean = 0;
  if (events > 0) {
    mean = Math.floor(attendees * 1000 / events);
  }
  const best = query.topEvent(state);
  const lines = [
    "STATS events=" + events +
      " players=" + Object.keys(state.players).length +
      " games=" + Object.keys(state.games).length +
      " sessions=" + Object.keys(state.sessions).length +
      " attendees=" + attendees,
    "MEAN party_milli=" + mean + " top_event=" + best.id +
      " top_count=" + best.count + " undo_depth=" + history.depth(hist),
    "TIERS " + (best.id !== "-" ? tierSpread(state, best.id) : "-"),
  ];
  return { ok: true, lines };
}

module.exports = { TIER_ORDER, tierSpread, cmdStats };

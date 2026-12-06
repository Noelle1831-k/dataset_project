"use strict";

const parser = require("./parser");
const ranking = require("./ranking");
const storeModule = require("./store");

function formatTrack(tr) {
  const flag = tr.muted === 1 ? "1" : "0";
  return (
    "TRACK " +
    tr.id +
    " " +
    tr.instrument +
    " " +
    tr.tempo +
    " " +
    tr.start +
    " " +
    tr.duration +
    " " +
    tr.volume +
    " " +
    flag
  );
}

function parseListArgs(tokens) {
  let instrument = null;
  let sortKey = "id";
  let limit = -1;
  if (tokens.length >= 2 && tokens[1] !== "*") {
    if (!parser.isInstrument(tokens[1])) {
      return { err: parser.ERR_ARG, instrument: null, sortKey: null, limit: 0 };
    }
    instrument = tokens[1].toLowerCase();
  }
  if (tokens.length >= 3) {
    const key = tokens[2].toLowerCase();
    if (parser.SORT_KEYS.indexOf(key) < 0) {
      return { err: parser.ERR_ARG, instrument: null, sortKey: null, limit: 0 };
    }
    sortKey = key;
  }
  if (tokens.length >= 4) {
    limit = parser.parseBounded(tokens[3], 0, 1000);
    if (limit === null) {
      return { err: parser.ERR_RANGE, instrument: null, sortKey: null, limit: 0 };
    }
  }
  if (tokens.length > 4) {
    return { err: parser.ERR_SYNTAX, instrument: null, sortKey: null, limit: 0 };
  }
  return { err: null, instrument: instrument, sortKey: sortKey, limit: limit };
}

function filterTracks(store, instrument) {
  const rows = [];
  const all = store.all();
  for (let i = 0; i < all.length; i += 1) {
    const tr = all[i];
    if (instrument !== null && tr.instrument !== instrument) {
      continue;
    }
    rows.push(tr);
  }
  return rows;
}

function doList(store, tokens) {
  const args = parseListArgs(tokens);
  if (args.err !== null) {
    return ["ERR " + args.err];
  }
  const rows = filterTracks(store, args.instrument);
  let ordered = ranking.order(rows, args.sortKey, false);
  if (args.limit >= 0 && args.limit < ordered.length) {
    ordered = ordered.slice(0, args.limit);
  }
  const out = [];
  for (let i = 0; i < ordered.length; i += 1) {
    out.push(formatTrack(ordered[i]));
  }
  out.push("COUNT " + ordered.length);
  return out;
}

function doMix(rows) {
  const packed = ranking.packLanes(rows);
  const lanes = packed.lanes;
  const span = packed.span;
  const out = [];
  for (let i = 0; i < lanes.length; i += 1) {
    const lane = lanes[i];
    for (let j = 0; j < lane.rows.length; j += 1) {
      const tr = lane.rows[j];
      const end = tr.start + tr.duration;
      out.push("LANE " + i + " " + tr.id + " " + tr.start + " " + end);
    }
  }
  out.push("LANES " + lanes.length);
  out.push("SPAN " + span);
  return out;
}

function totalScore(rows) {
  let total = 0;
  for (let i = 0; i < rows.length; i += 1) {
    total += storeModule.trackScore(rows[i]);
  }
  return total;
}

module.exports = { formatTrack, parseListArgs, filterTracks, doList, doMix, totalScore };

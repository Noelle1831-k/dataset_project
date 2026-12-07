"use strict";

const parser = require("./parser");
const store = require("./store");

const CPS_BUDGET = 20;
const RAW_PENALTY = 5;

function err(code) {
  return ["ERR " + code];
}

function cue_chars(cue) {
  return cue.current_text().length;
}

function cue_risk(cue) {
  const chars = cue_chars(cue);
  const budget = Math.floor((cue.duration() * CPS_BUDGET) / 1000);
  const over = chars - budget;
  let risk = over > 0 ? over : 0;
  if (cue.status === "raw") {
    risk += RAW_PENALTY;
  }
  return risk;
}

function compare_rows(a, b) {
  if (a.risk !== b.risk) {
    return b.risk - a.risk;
  }
  if (a.start !== b.start) {
    return a.start - b.start;
  }
  return a.index - b.index;
}

function run(state, args) {
  if (args.length !== 2) {
    return err("ARGC");
  }
  if (!parser.valid_id(args[0])) {
    return err("BAD_ID");
  }
  const video = store.lookup(state.store, args[0]);
  if (video === undefined) {
    return err("NO_VIDEO");
  }
  const k = parser.parse_int(args[1]);
  if (k === null) {
    return err("NUM");
  }
  if (k <= 0 || k > 256) {
    return err("RANGE");
  }
  const scored = [];
  for (const cue of video.sorted_cues()) {
    scored.push({ risk: cue_risk(cue), start: cue.start, index: cue.index, cue: cue });
  }
  scored.sort(compare_rows);
  const kept = scored.slice(0, k);
  const lines = ["RANK " + video.vid + " " + kept.length];
  let pos = 1;
  for (const row of kept) {
    const cue = row.cue;
    lines.push(pos + " " + row.index + " " + row.risk + " " + cue_chars(cue) + " " + row.start + " " + cue.end);
    pos += 1;
  }
  return lines;
}

module.exports = {
  CPS_BUDGET,
  RAW_PENALTY,
  err,
  cue_chars,
  cue_risk,
  compare_rows,
  run
};

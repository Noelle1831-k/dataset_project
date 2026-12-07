"use strict";

const parser = require("./parser");
const store = require("./store");

function err(code) {
  return ["ERR " + code];
}

function cue_line(cue) {
  return cue.index + " " + cue.start + " " + cue.end + " " + cue.status + " " + cue.current_text();
}

function intersects(cue, low, high) {
  if (cue.start > high) {
    return false;
  }
  if (cue.end < low) {
    return false;
  }
  return true;
}

function run(state, args) {
  if (args.length !== 3) {
    return err("ARGC");
  }
  if (!parser.valid_id(args[0])) {
    return err("BAD_ID");
  }
  const video = store.lookup(state.store, args[0]);
  if (video === undefined) {
    return err("NO_VIDEO");
  }
  const low = parser.parse_int(args[1]);
  const high = parser.parse_int(args[2]);
  if (low === null || high === null) {
    return err("NUM");
  }
  if (low < 0 || high < 0 || low > high) {
    return err("RANGE");
  }
  const hits = [];
  for (const cue of video.sorted_cues()) {
    if (intersects(cue, low, high)) {
      hits.push(cue);
    }
  }
  const lines = ["QUERY " + video.vid + " " + hits.length];
  for (const cue of hits) {
    lines.push(cue_line(cue));
  }
  return lines;
}

module.exports = {
  err,
  cue_line,
  intersects,
  run
};

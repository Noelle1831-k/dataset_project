"use strict";

const { parseBoundedInt, arity } = require("./parser");
const { effectiveDuration } = require("./store");

function scoreTrack(track) {
  let total = 0;
  for (const cue of track.cues) {
    total += effectiveDuration(track, cue);
  }
  return [track.cues.length, total];
}

function rankTracks(tracks) {
  const rows = [];
  for (const track of tracks) {
    const [cues, total] = scoreTrack(track);
    rows.push([track.tid, cues, total]);
  }
  rows.sort((left, right) => {
    if (left[1] !== right[1]) {
      return right[1] - left[1];
    }
    if (left[2] !== right[2]) {
      return right[2] - left[2];
    }
    if (left[0] < right[0]) {
      return -1;
    }
    return left[0] > right[0] ? 1 : 0;
  });
  return rows;
}

function doTop(store, args) {
  if (!arity(args, 1)) {
    return ["ERR ARGS"];
  }
  const limit = parseBoundedInt(args[0], 1, 100);
  if (limit === null) {
    return ["ERR ARGS"];
  }
  const rows = rankTracks(store.activeTracks());
  const picked = rows.slice(0, limit);
  const lines = ["TOP " + picked.length];
  for (const row of picked) {
    lines.push("T " + row[0] + " " + row[1] + " " + row[2]);
  }
  lines.push("END");
  return lines;
}

function bestTrack(store) {
  const rows = rankTracks(store.activeTracks());
  if (rows.length === 0) {
    return null;
  }
  return rows[0];
}

module.exports = { scoreTrack, rankTracks, doTop, bestTrack };

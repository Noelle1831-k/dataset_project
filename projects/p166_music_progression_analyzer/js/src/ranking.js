"use strict";

const analytics = require("./analytics");

function trackScore(track) {
  return analytics.computeMetrics(track)[4];
}

function orderedTracks(store) {
  const rows = [];
  const tracks = store.allTracks();
  for (let i = 0; i < tracks.length; i += 1) {
    const track = tracks[i];
    rows.push({ score: trackScore(track), length: track.length(), tid: track.tid, track: track });
  }
  rows.sort(function (left, right) {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.length !== right.length) {
      return left.length - right.length;
    }
    if (left.tid < right.tid) {
      return -1;
    }
    if (left.tid > right.tid) {
      return 1;
    }
    return 0;
  });
  return rows;
}

function executeRank(store, k) {
  if (k < 1 || k > 50) {
    return ["ERR ARG"];
  }
  const rows = orderedTracks(store);
  let limit = k;
  if (limit > rows.length) {
    limit = rows.length;
  }
  const lines = ["RANK " + limit];
  for (let position = 0; position < limit; position += 1) {
    const row = rows[position];
    lines.push((position + 1) + " " + row.tid + " " + row.score + " " + row.length);
  }
  lines.push("END");
  return lines;
}

module.exports = {
  trackScore: trackScore,
  orderedTracks: orderedTracks,
  executeRank: executeRank,
};

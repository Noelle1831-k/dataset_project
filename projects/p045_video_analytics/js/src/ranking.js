"use strict";

const parser = require("./parser");

function compareRank(left, right) {
  const leftObjects = left.totalObjects();
  const rightObjects = right.totalObjects();
  if (leftObjects !== rightObjects) {
    return leftObjects > rightObjects ? -1 : 1;
  }
  const leftSegs = left.segmentCount();
  const rightSegs = right.segmentCount();
  if (leftSegs !== rightSegs) {
    return leftSegs > rightSegs ? -1 : 1;
  }
  if (left.duration !== right.duration) {
    return left.duration < right.duration ? -1 : 1;
  }
  if (left.vid !== right.vid) {
    return left.vid < right.vid ? -1 : 1;
  }
  return 0;
}

function selectVideos(videos, kind) {
  const picked = [];
  for (let i = 0; i < videos.length; i += 1) {
    const video = videos[i];
    if (kind === "ALL" || video.kind === kind) {
      picked.push(video);
    }
  }
  return picked;
}

function orderVideos(videos) {
  const ordered = videos.slice();
  ordered.sort(compareRank);
  return ordered;
}

function rankLines(ordered, k) {
  const lines = [];
  let count = 0;
  for (let i = 0; i < ordered.length; i += 1) {
    if (count >= k) {
      break;
    }
    const video = ordered[i];
    lines.push("RANK " + video.vid + " " + String(video.totalObjects()) + " "
      + String(video.segmentCount()) + " " + String(video.duration));
    count += 1;
  }
  lines.push("END " + String(count));
  return lines;
}

function topVideos(st, kind, k) {
  const all = Array.from(st.videos.values());
  const ordered = orderVideos(selectVideos(all, kind));
  return ordered.slice(0, k);
}

function handleRank(st, tokens) {
  if (tokens.length !== 3) {
    return "ERR ARGS";
  }
  let kind = parser.parseKind(tokens[1]);
  if (tokens[1] === "ALL") {
    kind = "ALL";
  }
  if (kind === null) {
    return "ERR ARGS";
  }
  const k = parser.parseRange(tokens[2], 1, 100000);
  if (k === null) {
    return "ERR ARGS";
  }
  const ordered = topVideos(st, kind, k);
  return rankLines(ordered, k).join("\n");
}

module.exports = { compareRank, selectVideos, orderVideos, rankLines, topVideos, handleRank };

"use strict";

const parser = require("./parser");

function segmentKey(seg) {
  return [seg.start, seg.end, seg.sid];
}

function compareSegments(left, right) {
  if (left.start !== right.start) {
    return left.start < right.start ? -1 : 1;
  }
  if (left.end !== right.end) {
    return left.end < right.end ? -1 : 1;
  }
  if (left.sid !== right.sid) {
    return left.sid < right.sid ? -1 : 1;
  }
  return 0;
}

function sortSegments(segs) {
  const ordered = segs.slice();
  ordered.sort(compareSegments);
  return ordered;
}

function formatSegment(seg) {
  const dur = seg.end - seg.start;
  return "SEG " + String(seg.sid) + " " + seg.action + " " + seg.obj + " " + String(seg.count)
    + " " + String(seg.start) + " " + String(seg.end) + " " + String(dur);
}

function listLines(video) {
  const lines = [];
  const ordered = sortSegments(video.segs);
  for (let i = 0; i < ordered.length; i += 1) {
    lines.push(formatSegment(ordered[i]));
  }
  lines.push("END " + String(ordered.length));
  return lines;
}

function handleList(st, tokens) {
  if (tokens.length !== 2) {
    return "ERR ARGS";
  }
  const vid = tokens[1];
  if (!parser.validName(vid)) {
    return "ERR ARGS";
  }
  const video = st.find(vid);
  if (video === null) {
    return "ERR NO_VID";
  }
  return listLines(video).join("\n");
}

function selectByPredicate(videos, predicate) {
  const picked = [];
  for (let i = 0; i < videos.length; i += 1) {
    if (predicate(videos[i])) {
      picked.push(videos[i]);
    }
  }
  return picked;
}

module.exports = { segmentKey, sortSegments, formatSegment, listLines, handleList, selectByPredicate };

"use strict";

const parser = require("./parser");
const store = require("./store");

function ordered(st, vid) {
  const video = store.getVideo(st, vid);
  if (video === null) {
    return null;
  }
  return store.sortedSegments(video);
}

function segLines(segments) {
  const lines = [];
  for (const seg of segments) {
    lines.push("SEG " + seg.sid + " " + seg.start + " " + seg.end + " " + seg.text);
  }
  return lines;
}

function handleList(st, rest) {
  const parts = parser.tokens(rest);
  if (parts.length !== 1) {
    return ["ERR ARGS"];
  }
  const vid = parser.parseName(parts[0]);
  const segments = ordered(st, vid);
  if (segments === null) {
    return ["ERR NOVID"];
  }
  return ["OK LIST " + segments.length].concat(segLines(segments));
}

function handleFind(st, rest) {
  const parts = parser.splitHead(rest, 2);
  if (parts === null) {
    return ["ERR ARGS"];
  }
  const vid = parser.parseName(parts[0]);
  const segments = ordered(st, vid);
  if (segments === null) {
    return ["ERR NOVID"];
  }
  const needle = parts[1].split(/\s+/).filter((word) => word.length > 0)
    .join(" ").toLowerCase();
  if (!needle) {
    return ["ERR ARGS"];
  }
  const hits = [];
  for (const seg of segments) {
    if (seg.text.toLowerCase().indexOf(needle) >= 0) {
      hits.push(seg);
    }
  }
  return ["OK FIND " + hits.length].concat(segLines(hits));
}

function rangeScan(st, vid, low, high) {
  const segments = ordered(st, vid);
  if (segments === null) {
    return [];
  }
  const hits = [];
  for (const seg of segments) {
    if (seg.start >= low && seg.end <= high) {
      hits.push(seg);
    }
  }
  return hits;
}

module.exports = { ordered, segLines, handleList, handleFind, rangeScan };

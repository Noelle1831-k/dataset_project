"use strict";

const parser = require("./parser");
const store = require("./store");

function pad(value, width) {
  let text = String(value);
  while (text.length < width) {
    text = "0" + text;
  }
  return text;
}

function timestamp(ms, comma) {
  const hours = Math.floor(ms / 3600000);
  const minutes = Math.floor((ms % 3600000) / 60000);
  const seconds = Math.floor((ms % 60000) / 1000);
  const frac = ms % 1000;
  const glue = comma ? "," : ".";
  return pad(hours, 2) + ":" + pad(minutes, 2) + ":" + pad(seconds, 2) +
    glue + pad(frac, 3);
}

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const mid = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function countStartsBelow(starts, target) {
  let low = 0;
  let high = starts.length;
  while (low < high) {
    const mid = Math.floor((low + high) / 2);
    if (starts[mid] < target) {
      low = mid + 1;
    } else {
      high = mid;
    }
  }
  return low;
}

function overlapPairs(segments) {
  const starts = [];
  for (const seg of segments) {
    starts.push(seg.start);
  }
  let pairs = 0;
  for (let index = 0; index < segments.length; index += 1) {
    const reach = countStartsBelow(starts, segments[index].end);
    const extra = reach - (index + 1);
    if (extra > 0) {
      pairs += extra;
    }
  }
  return pairs;
}

function handleStats(st, rest) {
  const parts = parser.tokens(rest);
  if (parts.length !== 1) {
    return ["ERR ARGS"];
  }
  const vid = parser.parseName(parts[0]);
  const video = store.getVideo(st, vid);
  if (video === null) {
    return ["ERR NOVID"];
  }
  const segments = store.sortedSegments(video);
  const durations = [];
  let total = 0;
  for (const seg of segments) {
    const span = seg.end - seg.start;
    total += span;
    durations.push(span);
  }
  const count = segments.length;
  const coverage = video.duration > 0 ? Math.floor((total * 10000) / video.duration) : 0;
  const mean = count > 0 ? Math.floor(total / count) : 0;
  const median = medianOf(durations);
  let longest = 0;
  let best = -1;
  for (const seg of segments) {
    const span = seg.end - seg.start;
    if (span > best) {
      best = span;
      longest = seg.sid;
    }
  }
  const lines = ["OK STATS count=" + count + " total=" + total + " coverage=" +
    coverage + " mean=" + mean + " median=" + median + " longest=" + longest];
  const pairs = overlapPairs(segments);
  if (pairs > 0) {
    lines.push("OVERLAP " + pairs);
  }
  return lines;
}

function handleExport(st, rest) {
  const parts = parser.tokens(rest);
  if (parts.length !== 2) {
    return ["ERR ARGS"];
  }
  const vid = parser.parseName(parts[0]);
  const video = store.getVideo(st, vid);
  if (video === null) {
    return ["ERR NOVID"];
  }
  const fmt = parts[1].toLowerCase();
  if (fmt !== "srt" && fmt !== "vtt") {
    return ["ERR FMT"];
  }
  const segments = store.sortedSegments(video);
  const comma = fmt === "srt";
  const lines = ["OK EXPORT " + fmt + " " + segments.length];
  for (let index = 0; index < segments.length; index += 1) {
    const seg = segments[index];
    lines.push("CUE " + (index + 1) + " " + timestamp(seg.start, comma) + " " +
      timestamp(seg.end, comma) + " " + seg.text);
  }
  return lines;
}

module.exports = {
  pad, timestamp, medianOf, overlapPairs, handleStats, handleExport
};

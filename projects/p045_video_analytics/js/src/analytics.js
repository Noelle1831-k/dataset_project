"use strict";

const parser = require("./parser");
const query = require("./query");

function collectDurations(videos) {
  const durations = [];
  for (let i = 0; i < videos.length; i += 1) {
    const segs = videos[i].segs;
    for (let j = 0; j < segs.length; j += 1) {
      durations.push(segs[j].end - segs[j].start);
    }
  }
  durations.sort((left, right) => left - right);
  return durations;
}

function integerMean(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function lowerMedian(durations) {
  const n = durations.length;
  if (n === 0) {
    return 0;
  }
  return durations[Math.floor((n - 1) / 2)];
}

function maxCount(segments) {
  let best = 0;
  for (let i = 0; i < segments.length; i += 1) {
    if (segments[i].count > best) {
      best = segments[i].count;
    }
  }
  return best;
}

function summarize(videos) {
  let segs = 0;
  let objects = 0;
  let totalDur = 0;
  const allSegs = [];
  for (let i = 0; i < videos.length; i += 1) {
    const list = videos[i].segs;
    for (let j = 0; j < list.length; j += 1) {
      const seg = list[j];
      segs += 1;
      objects += seg.count;
      totalDur += seg.end - seg.start;
      allSegs.push(seg);
    }
  }
  const durations = collectDurations(videos);
  const meanDur = integerMean(totalDur, segs);
  const medDur = lowerMedian(durations);
  const biggest = maxCount(allSegs);
  return [videos.length, segs, objects, meanDur, medDur, biggest];
}

function formatStats(values) {
  return "STATS " + values.map((value) => String(value)).join(" ");
}

function handleStats(st, tokens) {
  if (tokens.length !== 2) {
    return "ERR ARGS";
  }
  const scope = parser.parseScope(tokens[1]);
  if (scope === null) {
    return "ERR ARGS";
  }
  let videos = [];
  if (scope === "ALL") {
    videos = Array.from(st.videos.values());
  } else {
    const video = st.find(scope);
    if (video === null) {
      return "ERR NO_VID";
    }
    videos = [video];
  }
  return formatStats(summarize(videos));
}

function statsForKind(st, kind) {
  const all = Array.from(st.videos.values());
  const videos = query.selectByPredicate(all, (video) => video.kind === kind);
  return summarize(videos);
}

module.exports = { collectDurations, integerMean, lowerMedian, maxCount, summarize, formatStats, handleStats, statsForKind };

"use strict";

const { MAX_CONF, cueDuration, cueCount, averageConf } = require("./domain");

function createFilterSpec() {
  return {
    trackId: null,
    lang: null,
    color: null,
    minConf: 0,
    maxConf: MAX_CONF,
    minDuration: 0,
    sortKey: "conf",
    order: "desc",
    limit: 1000,
  };
}

function primaryValue(track, cue, sortKey) {
  if (sortKey === "conf") {
    return cue.confidence;
  }
  if (sortKey === "start") {
    return cue.startMs;
  }
  if (sortKey === "end") {
    return cue.endMs;
  }
  return track.trackId;
}

function compareCues(left, right, spec) {
  const leftValue = primaryValue(left[0], left[1], spec.sortKey);
  const rightValue = primaryValue(right[0], right[1], spec.sortKey);
  if (leftValue !== rightValue) {
    if (spec.order === "asc") {
      return leftValue < rightValue ? -1 : 1;
    }
    return leftValue > rightValue ? -1 : 1;
  }
  if (left[0].trackId !== right[0].trackId) {
    return left[0].trackId < right[0].trackId ? -1 : 1;
  }
  if (left[1].startMs !== right[1].startMs) {
    return left[1].startMs < right[1].startMs ? -1 : 1;
  }
  if (left[1].endMs !== right[1].endMs) {
    return left[1].endMs < right[1].endMs ? -1 : 1;
  }
  return 0;
}

function selectCues(registry, spec) {
  const matched = registry.allCues().filter(([track, cue]) => {
    if (spec.trackId !== null && track.trackId !== spec.trackId) {
      return false;
    }
    if (spec.lang !== null && track.lang !== spec.lang) {
      return false;
    }
    if (spec.color !== null && cue.color !== spec.color) {
      return false;
    }
    if (cue.confidence < spec.minConf || cue.confidence > spec.maxConf) {
      return false;
    }
    if (cueDuration(cue) < spec.minDuration) {
      return false;
    }
    return true;
  });
  matched.sort((left, right) => compareCues(left, right, spec));
  return { matched: matched.length, rows: matched.slice(0, spec.limit) };
}

function rankTracks(registry, top) {
  const ranked = registry.allTracks().filter((track) => cueCount(track) > 0);
  ranked.sort((left, right) => {
    const averageDelta = averageConf(right) - averageConf(left);
    if (averageDelta !== 0) {
      return averageDelta;
    }
    const countDelta = cueCount(right) - cueCount(left);
    if (countDelta !== 0) {
      return countDelta;
    }
    return left.trackId < right.trackId ? -1 : 1;
  });
  return ranked.slice(0, top);
}

function durationTotal(pairs) {
  let total = 0;
  for (const [, cue] of pairs) {
    total += cueDuration(cue);
  }
  return total;
}

module.exports = { createFilterSpec, selectCues, rankTracks, durationTotal };

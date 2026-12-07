"use strict";

const parser = require("./parser");

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const mid = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function statsScenes(store, args) {
  if (args.length !== 1) {
    return "ERR BAD_ARGS";
  }
  const domainTok = args[0];
  let domain = null;
  if (domainTok !== "*") {
    domain = parser.normalizeDomain(domainTok);
    if (domain === null) {
      return "ERR BAD_DOMAIN";
    }
  }
  const ids = [];
  for (const sid of store.ids()) {
    const scene = store.get(sid);
    if (domain === null || scene.domain === domain) {
      ids.push(sid);
    }
  }
  const selected = new Set(ids);
  const durations = [];
  const complexities = [];
  let totalDuration = 0;
  let totalLayers = 0;
  for (const sid of ids) {
    const scene = store.get(sid);
    durations.push(scene.duration);
    complexities.push(scene.complexity);
    totalDuration += scene.duration;
    totalLayers += scene.layers;
  }
  const count = ids.length;
  const average = count === 0 ? 0 : Math.floor(totalDuration / count);
  const median = medianOf(durations);
  let maxComplexity = 0;
  for (const value of complexities) {
    if (value > maxComplexity) {
      maxComplexity = value;
    }
  }
  let linkCount = 0;
  for (const pair of store.edgePairs()) {
    if (selected.has(pair[0]) && selected.has(pair[1])) {
      linkCount += 1;
    }
  }
  return "OK STATS " + count + " " + totalDuration + " " + average + " " +
    median + " " + maxComplexity + " " + totalLayers + " " + linkCount;
}

module.exports = { medianOf, statsScenes };

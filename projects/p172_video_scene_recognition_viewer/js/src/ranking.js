"use strict";

const { parseInteger } = require("./parser");
const { buildScenes } = require("./store");

function videoMetric(video, metric) {
  const scenes = buildScenes(video);
  if (metric === "scenes") {
    return scenes.length;
  }
  if (metric === "frames") {
    return video.frames.length;
  }
  if (metric === "duration") {
    return video.duration;
  }
  let peak = 0;
  for (const scene of scenes) {
    if (scene.peakMotion > peak) {
      peak = scene.peakMotion;
    }
  }
  return peak;
}

function handleTop(store, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const limit = parseInteger(args[0], 1, 32);
  const metric = args[1].toLowerCase();
  if (!["scenes", "frames", "duration", "motion"].includes(metric)) {
    return ["ERR METRIC"];
  }
  if (limit === null) {
    return ["ERR ARG"];
  }
  const rows = [];
  for (const video of store.videos) {
    rows.push({ value: videoMetric(video, metric), ident: video.ident });
  }
  rows.sort((a, b) => {
    if (a.value !== b.value) {
      return b.value - a.value;
    }
    return a.ident < b.ident ? -1 : a.ident > b.ident ? 1 : 0;
  });
  const kept = rows.slice(0, limit);
  const lines = ["RANK " + String(kept.length)];
  for (let pos = 0; pos < kept.length; pos += 1) {
    lines.push("R " + String(pos + 1) + " " + kept[pos].ident + " " + String(kept[pos].value));
  }
  return lines;
}

module.exports = { videoMetric, handleTop };

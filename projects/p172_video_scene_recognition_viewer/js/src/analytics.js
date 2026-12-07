"use strict";

const { buildScenes } = require("./store");

function median(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function collectScenes(store) {
  const result = [];
  for (const video of store.videos) {
    result.push(...buildScenes(video));
  }
  return result;
}

function allFrames(store) {
  const result = [];
  for (const video of store.videos) {
    result.push(...video.frames);
  }
  return result;
}

function summaryRow(label, videos) {
  const frames = [];
  const scenes = [];
  let duration = 0;
  for (const video of videos) {
    frames.push(...video.frames);
    scenes.push(...buildScenes(video));
    duration += video.duration;
  }
  if (frames.length === 0) {
    return null;
  }
  let brightTotal = 0;
  let peak = 0;
  for (const frame of frames) {
    brightTotal += frame.brightness;
    if (frame.motion > peak) {
      peak = frame.motion;
    }
  }
  const spans = scenes.map((scene) => scene.span());
  let spanTotal = 0;
  for (const span of spans) {
    spanTotal += span;
  }
  const meanSpan = Math.floor(spanTotal / spans.length);
  let row = "STATS " + label + " " + String(videos.length) + " " + String(frames.length);
  row += " " + String(scenes.length) + " " + String(duration);
  row += " " + String(Math.floor(brightTotal / frames.length)) + " " + String(peak);
  row += " " + String(meanSpan) + " " + String(median(spans));
  return row;
}

function handleStats(store, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  let row = null;
  if (args[0].toUpperCase() === "ALL") {
    row = summaryRow("ALL", store.videos);
  } else {
    const video = store.findVideo(args[0]);
    if (video === null) {
      return ["ERR NOTFOUND"];
    }
    row = summaryRow(video.ident, [video]);
  }
  if (row === null) {
    return ["ERR NOFRAMES"];
  }
  return [row];
}

module.exports = { median, collectScenes, allFrames, summaryRow, handleStats };

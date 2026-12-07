"use strict";

const { parseInteger } = require("./parser");
const { buildScenes } = require("./store");

function sceneValue(scene, metric) {
  if (metric === "brightness") {
    return scene.avgBrightness;
  }
  if (metric === "motion") {
    return scene.peakMotion;
  }
  if (metric === "frames") {
    return scene.count;
  }
  return scene.span();
}

function handleScene(store, args) {
  if (args.length < 1 || args.length > 2) {
    return ["ERR SYNTAX"];
  }
  const video = store.findVideo(args[0]);
  if (video === null) {
    return ["ERR NOTFOUND"];
  }
  let limit = 256;
  if (args.length === 2) {
    const parsed = parseInteger(args[1], 1, 256);
    if (parsed === null) {
      return ["ERR ARG"];
    }
    limit = parsed;
  }
  const scenes = buildScenes(video);
  const lines = ["COUNT " + String(scenes.length)];
  for (let i = 0; i < Math.min(limit, scenes.length); i += 1) {
    const scene = scenes[i];
    let row = "SCENE " + video.ident + " " + String(i + 1) + " " + String(scene.start);
    row += " " + String(scene.end) + " " + String(scene.count);
    row += " " + String(scene.avgBrightness) + " " + String(scene.peakMotion);
    row += " " + String(scene.avgHue);
    lines.push(row);
  }
  return lines;
}

function handleQuery(store, args) {
  if (args.length === 0) {
    return ["ERR SYNTAX"];
  }
  const mode = args[0].toUpperCase();
  if (mode === "VIDEOS") {
    if (args.length !== 2) {
      return ["ERR SYNTAX"];
    }
    const minimum = parseInteger(args[1], 0, 256);
    if (minimum === null) {
      return ["ERR ARG"];
    }
    const found = [];
    for (const video of store.videos) {
      const count = buildScenes(video).length;
      if (count >= minimum) {
        found.push({ ident: video.ident, scenes: count, frames: video.frames.length,
          duration: video.duration });
      }
    }
    found.sort((a, b) => (a.ident < b.ident ? -1 : a.ident > b.ident ? 1 : 0));
    const lines = ["COUNT " + String(found.length)];
    for (const row of found) {
      lines.push("V " + row.ident + " " + String(row.scenes) + " " + String(row.frames)
        + " " + String(row.duration));
    }
    return lines;
  }
  if (mode === "SCENES") {
    if (args.length !== 4) {
      return ["ERR SYNTAX"];
    }
    const metric = args[1].toLowerCase();
    const low = parseInteger(args[2], 0, 1000000000);
    const high = parseInteger(args[3], 0, 1000000000);
    if (!["brightness", "motion", "frames", "span"].includes(metric) || low === null) {
      return ["ERR METRIC"];
    }
    if (high === null || low > high) {
      return ["ERR RANGE"];
    }
    const rows = [];
    for (const video of store.videos) {
      const scenes = buildScenes(video);
      for (let index = 0; index < scenes.length; index += 1) {
        const scene = scenes[index];
        const value = sceneValue(scene, metric);
        if (value < low || value > high) {
          continue;
        }
        rows.push({ value, ident: video.ident, index: index + 1, start: scene.start,
          end: scene.end });
      }
    }
    rows.sort((a, b) => {
      if (a.value !== b.value) {
        return a.value - b.value;
      }
      if (a.ident !== b.ident) {
        return a.ident < b.ident ? -1 : 1;
      }
      return a.start - b.start;
    });
    const lines = ["COUNT " + String(rows.length)];
    for (const row of rows) {
      lines.push("Q " + row.ident + " " + String(row.index) + " " + String(row.start)
        + " " + String(row.end) + " " + String(row.value));
    }
    return lines;
  }
  return ["ERR ARG"];
}

module.exports = { sceneValue, handleScene, handleQuery };

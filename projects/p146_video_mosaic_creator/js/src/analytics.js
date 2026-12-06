"use strict";

const { CommandError } = require("./parser");
const ranking = require("./ranking");

function medianValue(values) {
  const size = values.length;
  if (size === 0) {
    return 0;
  }
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function statsReport(store, pid) {
  const project = store.project(pid);
  if (project === undefined) {
    throw new CommandError("NOT_FOUND");
  }
  const clips = store.projectClips(pid);
  let rawTotal = 0;
  let effTotal = 0;
  for (const clip of clips) {
    rawTotal += clip.durationMs;
    effTotal += ranking.effectiveMs(clip);
  }
  const values = clips
    .map((clip) => ranking.effectiveMs(clip))
    .sort((left, right) => left - right);
  const count = clips.length;
  const mean = count > 0 ? Math.floor(effTotal / count) : 0;
  const median = medianValue(values);
  const minimum = count > 0 ? values[0] : 0;
  const maximum = count > 0 ? values[count - 1] : 0;
  const coverage = Math.floor((count * 10000) / store.cellCount(project));
  return (
    `STATS ${pid} clips=${count} raw=${rawTotal} eff=${effTotal} ` +
    `mean=${mean} median=${median} min=${minimum} max=${maximum} coverage=${coverage}`
  );
}

module.exports = { medianValue, statsReport };

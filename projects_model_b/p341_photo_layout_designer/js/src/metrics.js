"use strict";

const domain = require("./domain");

function totalArea(frames) {
  let total = 0;
  for (let i = 0; i < frames.length; i += 1) {
    total += domain.frameArea(frames[i]);
  }
  return total;
}

function coverageBps(used, canvas) {
  if (canvas <= 0) {
    return 0;
  }
  return Math.floor((used * 10000) / canvas);
}

function meanArea(frames) {
  if (frames.length === 0) {
    return 0;
  }
  return Math.floor(totalArea(frames) / frames.length);
}

function medianArea(frames) {
  if (frames.length === 0) {
    return 0;
  }
  const areas = frames.map((frame) => domain.frameArea(frame)).sort((a, b) => a - b);
  const mid = Math.floor(areas.length / 2);
  if (areas.length % 2 === 1) {
    return areas[mid];
  }
  return Math.floor((areas[mid - 1] + areas[mid]) / 2);
}

function borderTotal(frames) {
  let total = 0;
  for (let i = 0; i < frames.length; i += 1) {
    total += domain.ringPx(frames[i]);
  }
  return total;
}

function outliers(frames, mean) {
  const counts = { small: 0, large: 0 };
  if (mean <= 0) {
    return counts;
  }
  for (let i = 0; i < frames.length; i += 1) {
    const area = domain.frameArea(frames[i]);
    if (area * 2 < mean) {
      counts.small += 1;
    }
    if (area > 2 * mean) {
      counts.large += 1;
    }
  }
  return counts;
}

function evaluateMetrics(layout) {
  const frames = Array.from(layout.frames.values());
  const canvas = domain.canvasArea(layout);
  const used = Math.min(totalArea(frames), canvas);
  const mean = meanArea(frames);
  const pair = outliers(frames, mean);
  return {
    frames,
    canvas,
    used,
    free: canvas - used,
    coverage: coverageBps(used, canvas),
    mean,
    median: medianArea(frames),
    borderPx: borderTotal(frames),
    small: pair.small,
    large: pair.large,
  };
}

function formatFrame(layoutId, frame) {
  const center = domain.centerOf(frame);
  return "FRAME " + layoutId + " " + frame.photo +
    " x=" + frame.x + " y=" + frame.y + " w=" + frame.w + " h=" + frame.h +
    " border=" + frame.border + " z=" + frame.zorder +
    " area=" + domain.frameArea(frame) + " center=" + center[0] + "," + center[1];
}

function formatFit(layout) {
  const stats = evaluateMetrics(layout);
  return "FIT " + layout.ident + " frames=" + stats.frames.length +
    " coverage_bps=" + stats.coverage + " used_px=" + stats.used + " free_px=" + stats.free;
}

function formatRank(index, frame) {
  return "RANK " + index + " " + frame.photo + " area=" + domain.frameArea(frame) +
    " border=" + frame.border + " z=" + frame.zorder;
}

function formatReport(layout, bordered, hero) {
  const stats = evaluateMetrics(layout);
  const heroId = hero === null ? "-" : hero.photo;
  return "REPORT " + layout.ident + " canvas=" + layout.width + "x" + layout.height +
    " frames=" + stats.frames.length + " used_px=" + stats.used +
    " coverage_bps=" + stats.coverage + " mean_area=" + stats.mean +
    " median_area=" + stats.median + " border_px=" + stats.borderPx +
    " bordered=" + bordered + " hero=" + heroId +
    " small=" + stats.small + " large=" + stats.large;
}

module.exports = {
  totalArea, coverageBps, meanArea, medianArea, borderTotal, outliers,
  evaluateMetrics, formatFrame, formatFit, formatRank, formatReport,
};

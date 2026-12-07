"use strict";

const domain = require("./domain");

function medianMs(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function percentileMs(values, percent) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  let index = Math.floor((ordered.length * percent) / 100);
  if (index >= ordered.length) {
    index = ordered.length - 1;
  }
  return ordered[index];
}

function outlierCount(values, medianValue) {
  const limit = medianValue * 2;
  let total = 0;
  for (let i = 0; i < values.length; i += 1) {
    if (values[i] > limit) {
      total += 1;
    }
  }
  return total;
}

function summarize(effects, capacityValue) {
  const values = effects.map((row) => row.eff);
  const filled = values.length;
  let total = 0;
  let loop = 0;
  for (let i = 0; i < values.length; i += 1) {
    total += values[i];
    if (values[i] > loop) {
      loop = values[i];
    }
  }
  const med = medianMs(values);
  return {
    filled,
    capacity: capacityValue,
    loopMs: loop,
    totalMs: total,
    meanMs: domain.average(total, filled),
    medianMs: med,
    p90Ms: percentileMs(values, 90),
    outliers: outlierCount(values, med),
    utilBp: capacityValue > 0 ? Math.floor((filled * domain.SPEED_UNIT) / capacityValue) : 0,
  };
}

function formatFilter(minMotion, tag, matched) {
  return `FILTER min_motion=${minMotion} tag=${tag} matched=${matched}`;
}

function formatMatch(clip, cell) {
  const slot = cell === null ? "-" : String(cell);
  return `MATCH id=${clip.clipId} dur=${clip.durationMs} motion=${clip.motion} tag=${clip.tag} cell=${slot}`;
}

function formatRender(stats, speedBp) {
  return (
    `RENDER speed_bp=${speedBp} cells=${stats.filled}/${stats.capacity} loop_ms=${stats.loopMs} ` +
    `total_ms=${stats.totalMs} mean_ms=${stats.meanMs} median_ms=${stats.medianMs} ` +
    `p90_ms=${stats.p90Ms} outliers=${stats.outliers} util_bp=${stats.utilBp}`
  );
}

function formatTop(rank, row) {
  return `TOP rank=${rank} id=${row.clip.clipId} motion=${row.clip.motion} eff_ms=${row.eff}`;
}

module.exports = {
  medianMs,
  percentileMs,
  outlierCount,
  summarize,
  formatFilter,
  formatMatch,
  formatRender,
  formatTop,
};

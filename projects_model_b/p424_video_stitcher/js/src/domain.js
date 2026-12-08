"use strict";

const MODES = ["cut", "fade", "wipe"];
const FIELD_LIMITS = {
  duration: [100, 600000], fps: [1, 240], width: [16, 7680],
  height: [16, 4320], bitrate: [100, 200000], quality: [0, 1000],
};
const FIELDS = Object.keys(FIELD_LIMITS);

function validField(name, value) {
  const range = FIELD_LIMITS[name];
  return Number.isInteger(value) && value >= range[0] && value <= range[1];
}

function assembleProject(pid, clipIds, mode, requested, clips) {
  const selected = clipIds.map((cid) => clips[cid]);
  let total = selected.reduce((sum, clip) => sum + clip.duration, 0);
  let clamped = 0;
  let penalty = 0;
  for (let i = 0; i < selected.length - 1; i += 1) {
    const left = selected[i];
    const right = selected[i + 1];
    const capDiv = mode === "fade" ? 2 : 3;
    const cap = Math.floor(Math.min(left.duration, right.duration) / capDiv);
    const overlap = mode === "cut" ? 0 : Math.min(requested, cap);
    if (mode !== "cut" && overlap < requested) clamped += 1;
    total -= overlap;
    penalty += Math.min(1200, Math.floor(Math.abs(
      left.width * left.height - right.width * right.height) / 500));
    penalty += Math.min(600, Math.floor(Math.abs(left.bitrate - right.bitrate) / 25));
    penalty += Math.abs(left.fps - right.fps) * 20;
  }
  const meanQuality = Math.floor(
    selected.reduce((sum, clip) => sum + clip.quality, 0) / selected.length);
  const bonus = { cut: 0, fade: 120, wipe: 80 }[mode];
  const smooth = Math.max(0, Math.min(10000, meanQuality * 10 - penalty + bonus));
  const tags = [];
  if (total > 180000) tags.push("LONG_FORM");
  if (smooth < 6000) tags.push("LOW_SMOOTHNESS");
  return {
    id: pid, clipIds: [...clipIds], mode, requested, total, smooth, clamped,
    alerts: tags.length ? tags.join("|") : "NONE",
  };
}

module.exports = { MODES, FIELD_LIMITS, FIELDS, validField, assembleProject };

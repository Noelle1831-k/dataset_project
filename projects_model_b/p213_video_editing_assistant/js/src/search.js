"use strict";

const { ACTIONS, SORTS } = require("./domain");

function compareId(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function clipRow(clip) {
  return `ROW id=${clip.id} dur=${clip.dur} quality=${clip.quality}`
    + ` motion=${clip.motion} tilt=${clip.tilt} score=${clip.score} action=${clip.action}`;
}

function orderClips(clips, sortKey, descending) {
  const copy = clips.slice();
  if (sortKey === "id") {
    copy.sort((left, right) => compareId(left.id, right.id) * (descending ? -1 : 1));
    return copy;
  }
  const field = sortKey === "duration" ? "dur" : sortKey;
  copy.sort((left, right) => {
    const delta = left[field] - right[field];
    if (delta !== 0) return descending ? -delta : delta;
    return compareId(left.id, right.id);
  });
  return copy;
}

function filterClips(clips, qmin = 0, qmax = 100, dmax = 600000,
  action = undefined, sortKey = "score", descending = true, limit = 100) {
  if (!SORTS.includes(sortKey) || limit < 0) throw new Error("ARG");
  const selected = clips.filter((clip) => {
    if (clip.quality < qmin || clip.quality > qmax) return false;
    if (clip.dur > dmax) return false;
    return action === undefined || clip.action === action;
  });
  return orderClips(selected, sortKey, descending).slice(0, limit);
}

function leaderboard(clips, limit, metric = "score", descending = true) {
  if (!["score", "quality", "duration"].includes(metric)) throw new Error("ARG");
  const field = metric === "duration" ? "dur" : metric;
  return orderClips(clips, metric, descending).slice(0, limit).map((clip, index) =>
    `RANK rank=${index + 1} id=${clip.id} value=${clip[field]}`);
}

function filterLines(clips, options) {
  const rows = filterClips(clips, options.qmin, options.qmax, options.dmax,
    options.action, options.sortKey, options.descending, options.limit);
  return [`COUNT ${rows.length}`, ...rows.map(clipRow)];
}

function isAction(value) {
  return ACTIONS.includes(value.toUpperCase());
}

module.exports = { clipRow, orderClips, filterClips, leaderboard, filterLines, isAction };

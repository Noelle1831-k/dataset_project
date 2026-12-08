"use strict";

const { normalizeInstrument, normalizeStyle, pitchBounds, trackBeats,
  trackVelocity } = require("./domain");
const { LexError, parseIntStrict } = require("./lexer");

function averageDuration(track) {
  if (track.notes.length === 0) return 0;
  return Math.floor(trackBeats(track) * 10000 / track.notes.length);
}

function velocityAverage(track) {
  if (track.notes.length === 0) return 0;
  return Math.floor(trackVelocity(track) / track.notes.length);
}

function query(args, tracks) {
  const style = Object.prototype.hasOwnProperty.call(args, "style")
    ? normalizeStyle(args.style) : null;
  const instrument = Object.prototype.hasOwnProperty.call(args, "instrument")
    ? normalizeInstrument(args.instrument) : null;
  const minimum = parseIntStrict(args, "min_notes", false, 0, 0, 64);
  const maximum = parseIntStrict(args, "max_notes", false, 64, 0, 64);
  const limit = parseIntStrict(args, "limit", false, 10, 1, 50);
  const sortKey = Object.prototype.hasOwnProperty.call(args, "sort") ? args.sort : "id";
  const order = Object.prototype.hasOwnProperty.call(args, "order") ? args.order : "asc";
  if (!["id", "notes", "beats", "avgdur"].includes(sortKey) ||
      !["asc", "desc"].includes(order)) {
    throw new LexError("ARG");
  }
  const selected = tracks.filter((track) => {
    if (style !== null && track.style !== style) return false;
    if (instrument !== null && track.instrument !== instrument) return false;
    if (track.notes.length < minimum || track.notes.length > maximum) return false;
    return true;
  });
  selected.sort((left, right) => {
    if (sortKey === "id") return left.ident < right.ident ? -1 : (left.ident > right.ident ? 1 : 0);
    let delta = 0;
    if (sortKey === "notes") delta = left.notes.length - right.notes.length;
    if (sortKey === "beats") delta = trackBeats(left) - trackBeats(right);
    if (sortKey === "avgdur") delta = averageDuration(left) - averageDuration(right);
    if (order === "desc") delta = -delta;
    if (delta !== 0) return delta;
    return left.ident < right.ident ? -1 : (left.ident > right.ident ? 1 : 0);
  });
  const page = selected.slice(0, limit);
  const lines = [`OK QUERY count=${page.length}`];
  for (const track of page) {
    const bounds = pitchBounds(track);
    lines.push(`TRACK id=${track.ident} style=${track.style} instrument=${track.instrument} tempo=${track.tempo} notes=${track.notes.length} beats=${trackBeats(track)} avgdur_bp=${averageDuration(track)} low=${bounds.low} high=${bounds.high} velavg=${velocityAverage(track)}`);
  }
  return lines;
}

function leaderboard(args, tracks) {
  const metric = Object.prototype.hasOwnProperty.call(args, "metric") ? args.metric : "";
  if (!["beats", "notes", "avgdur", "velocity"].includes(metric)) {
    throw new LexError("ARG");
  }
  const style = Object.prototype.hasOwnProperty.call(args, "style")
    ? normalizeStyle(args.style) : null;
  const limit = parseIntStrict(args, "limit", false, 3, 1, 20);
  const rows = [];
  for (const track of tracks) {
    if (style !== null && track.style !== style) continue;
    let value = trackVelocity(track);
    if (metric === "beats") value = trackBeats(track);
    if (metric === "notes") value = track.notes.length;
    if (metric === "avgdur") value = averageDuration(track);
    rows.push({ ident: track.ident, value });
  }
  rows.sort((left, right) => {
    if (right.value !== left.value) return right.value - left.value;
    return left.ident < right.ident ? -1 : (left.ident > right.ident ? 1 : 0);
  });
  const page = rows.slice(0, limit);
  const lines = [`OK LEADERBOARD count=${page.length}`];
  page.forEach((row, index) => {
    lines.push(`RANK rank=${index + 1} id=${row.ident} metric=${metric} value=${row.value}`);
  });
  return lines;
}

module.exports = { averageDuration, velocityAverage, query, leaderboard };

"use strict";

const { parseInteger, rejectUnknown } = require("./lexer");
const { progressionText, QUALITY_ORDER } = require("./domain");

function renderTrack(track) {
  return "TRACK id=" + track.ident + " key=" + track.key + " mode=" + track.mode +
    " len=" + track.length + " tension=" + track.tension +
    " complexity=" + track.complexity + " density=" + track.density +
    " chords=" + progressionText(track.chords);
}

function integerMean(values) {
  return Math.floor(values.reduce((total, value) => total + value, 0) / values.length);
}

function integerMedian(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function metricLine(label, values) {
  if (values.length === 0) return label + " mean=0 median=0 min=0 max=0";
  return label + " mean=" + integerMean(values) + " median=" + integerMedian(values) +
    " min=" + Math.min(...values) + " max=" + Math.max(...values);
}

function compareId(left, right) {
  if (left.ident < right.ident) return -1;
  if (left.ident > right.ident) return 1;
  return 0;
}

function applyReport(registry, args) {
  rejectUnknown(args, new Set(["top"]));
  const top = parseInteger(Object.prototype.hasOwnProperty.call(args, "top") ? args.top : "3", 0, 10);
  const tracks = registry.values();
  const lengths = tracks.map((track) => track.length);
  const tensions = tracks.map((track) => track.tension);
  const complexities = tracks.map((track) => track.complexity);
  const counters = registry.counters();
  const lines = ["REPORT tracks=" + tracks.length + " chords=" +
    lengths.reduce((total, value) => total + value, 0) + " major=" + counters.major +
    " minor=" + counters.minor];
  lines.push(metricLine("LENGTH", lengths));
  lines.push(metricLine("TENSION", tensions));
  lines.push(metricLine("COMPLEXITY", complexities));
  const counts = QUALITY_ORDER.map(() => 0);
  for (const track of tracks) {
    for (const chord of track.chords) counts[QUALITY_ORDER.indexOf(chord.quality)] += 1;
  }
  lines.push("QUALITY " + QUALITY_ORDER.map((name, index) => name + "=" + counts[index]).join(" "));
  const leaders = tracks.slice().sort((left, right) => {
    if (left.complexity !== right.complexity) return right.complexity - left.complexity;
    if (left.tension !== right.tension) return right.tension - left.tension;
    return compareId(left, right);
  });
  for (let index = 0; index < Math.min(top, leaders.length); index += 1) {
    const track = leaders[index];
    lines.push("TOP " + (index + 1) + " id=" + track.ident + " complexity=" + track.complexity);
  }
  return lines;
}

module.exports = { applyReport, integerMean, integerMedian, metricLine, renderTrack };

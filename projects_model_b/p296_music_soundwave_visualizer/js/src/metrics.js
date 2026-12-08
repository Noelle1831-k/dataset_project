"use strict";

const domain = require("./domain");

function mean(values) {
  if (values.length === 0) return 0;
  return Math.floor(values.reduce((total, value) => total + value, 0) /
    values.length);
}

function median(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const size = ordered.length;
  if (size === 0) return 0;
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile(values, percent) {
  const ordered = values.slice().sort((left, right) => left - right);
  if (ordered.length === 0) return 0;
  const index = Math.floor((ordered.length * percent + 99) / 100) - 1;
  return ordered[Math.min(Math.max(index, 0), ordered.length - 1)];
}

function view(track) {
  const data = domain.visualMetrics(track);
  data.id = track.trackId;
  data.bpm = track.bpm;
  data.duration = track.duration;
  data.style = track.style;
  data.color = track.color;
  data.zoom = track.zoom;
  return data;
}

function formatRow(data) {
  return "ROW id=" + data.id + " score=" + data.score +
    " peak=" + data.peak + " energy=" + data.energy +
    " complexity=" + data.complexity + " band=" + data.band;
}

function formatTrack(data) {
  return "TRACK id=" + data.id + " bpm=" + data.bpm +
    " duration=" + data.duration + " style=" + data.style +
    " color=" + data.color + " zoom=" + data.zoom +
    " score=" + data.score + " peak=" + data.peak +
    " energy=" + data.energy + " complexity=" + data.complexity +
    " band=" + data.band + " low=" + data.low +
    " mid=" + data.mid + " high=" + data.high;
}

function aggregateLines(repository) {
  const rows = repository.allTracks().map((track) => view(track));
  const scores = rows.map((row) => row.score);
  const peaks = rows.map((row) => row.peak);
  const focus = { low: 0, mid: 0, high: 0 };
  let energyTotal = 0;
  for (const row of rows) {
    focus[row.band] += 1;
    energyTotal += row.energy;
  }
  const first = "REPORT tracks=" + rows.length +
    " score_mean=" + mean(scores) + " score_median=" + median(scores) +
    " score_p90=" + percentile(scores, 90) + " peak_mean=" + mean(peaks) +
    " energy_total=" + energyTotal + " complexity_max=" +
    Math.max(...rows.map((row) => row.complexity)) +
    " focus_low=" + focus.low + " focus_mid=" + focus.mid +
    " focus_high=" + focus.high;
  const styleLine = "STYLE " + domain.STYLES.slice().sort().map((name) =>
    name + "=" + rows.filter((row) => row.style === name).length).join(" ");
  const colorLine = "COLOR " + domain.COLORS.slice().sort().map((name) =>
    name + "=" + rows.filter((row) => row.color === name).length).join(" ");
  return [first, styleLine, colorLine];
}

module.exports = {
  mean, median, percentile, view, formatRow, formatTrack, aggregateLines,
};

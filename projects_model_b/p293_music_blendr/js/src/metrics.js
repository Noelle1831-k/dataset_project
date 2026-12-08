"use strict";

const { energy } = require("./domain");

function metricValue(track, metric) {
  if (metric === "bpm") return track.bpm;
  if (metric === "gain") return track.gain;
  if (metric === "beats") return track.beats;
  return energy(track);
}

function energyValues(tracks) {
  return tracks.map((track) => energy(track));
}

function summaryLine(tracks) {
  const values = energyValues(tracks).sort((a, b) => a - b);
  const count = values.length;
  let total = 0;
  for (const value of values) total += value;
  const mean = Math.floor(total / count);
  const middle = Math.floor(count / 2);
  const median = count % 2 === 0
    ? Math.floor((values[middle - 1] + values[middle]) / 2)
    : values[middle];
  const maximum = values[count - 1];
  return `SUMMARY count=${count} mean=${mean} median=${median} max=${maximum}`;
}

function renderTrack(track) {
  return `TRACK id=${track.id} bpm=${track.bpm} gain=${track.gain} beats=${track.beats} energy=${energy(track)}`;
}

function renderAction(action, track) {
  return `OK ${action} id=${track.id} bpm=${track.bpm} gain=${track.gain} beats=${track.beats} energy=${energy(track)}`;
}

function renderRank(position, track, value) {
  return `RANK ${position} id=${track.id} value=${value}`;
}

module.exports = { metricValue, energyValues, summaryLine, renderTrack, renderAction, renderRank };

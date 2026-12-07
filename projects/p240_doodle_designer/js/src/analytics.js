"use strict";

const history = require("./history");

function statsView(doodle) {
  const count = doodle.strokes.length;
  let total = 0;
  const inks = [];
  for (const stroke of doodle.strokes) {
    total += stroke.ink;
    inks.push(stroke.ink);
  }
  inks.sort((a, b) => a - b);
  let mean = 0;
  let median = 0;
  let minimum = 0;
  let maximum = 0;
  if (count > 0) {
    mean = Math.floor(total / count);
    median = inks[Math.floor((count - 1) / 2)];
    minimum = inks[0];
    maximum = inks[count - 1];
  }
  const line = `STATS layers=${doodle.layers.length} strokes=${count} ` +
    `ink=${total} mean=${mean} median=${median} min=${minimum} ` +
    `max=${maximum} undo=${history.depth(doodle)}`;
  return [line];
}

function histogramView(doodle, buckets) {
  const counts = [];
  for (let index = 0; index < buckets; index += 1) {
    counts.push(0);
  }
  let maximum = 0;
  for (const stroke of doodle.strokes) {
    if (stroke.ink > maximum) {
      maximum = stroke.ink;
    }
  }
  for (const stroke of doodle.strokes) {
    const slot = Math.floor(stroke.ink * buckets / (maximum + 1));
    counts[slot] += 1;
  }
  return [`HIST ${buckets} ${counts.join(" ")}`];
}

module.exports = { statsView, histogramView };

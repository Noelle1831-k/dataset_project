"use strict";

const ranking = require("./ranking");

function imageStatistics(image) {
  const count = image.pixels.length;
  let total = 0;
  let smallest = 255;
  let largest = 0;
  for (const value of image.pixels) {
    total += value;
    if (value < smallest) {
      smallest = value;
    }
    if (value > largest) {
      largest = value;
    }
  }
  const mean = Math.floor(total / count);
  const focus = ranking.focusScore(image);
  return {
    count: count,
    min: smallest,
    max: largest,
    sum: total,
    mean: mean,
    focus: focus,
  };
}

function statsLine(image) {
  const values = imageStatistics(image);
  return "STATS " + image.ident + " " + values.count + " " + values.min
    + " " + values.max + " " + values.sum + " " + values.mean + " " + values.focus;
}

function statsCommand(store, ident) {
  const image = store.get(ident);
  if (image === undefined) {
    return "ERR NO_IMAGE";
  }
  return statsLine(image);
}

module.exports = { imageStatistics, statsLine, statsCommand };

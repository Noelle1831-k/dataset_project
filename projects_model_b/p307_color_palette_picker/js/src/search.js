"use strict";

function swatchOrder(a, b) {
  if (a.weight !== b.weight) {
    return b.weight - a.weight;
  }
  if (a.lum !== b.lum) {
    return b.lum - a.lum;
  }
  if (a.hex < b.hex) {
    return -1;
  }
  if (a.hex > b.hex) {
    return 1;
  }
  return 0;
}

function orderedColors(colors) {
  return colors.slice().sort(swatchOrder);
}

function filterColors(colors, minimum, bucket) {
  const matched = colors.filter((color) => {
    if (color.weight < minimum) {
      return false;
    }
    if (bucket >= 0 && color.bucket !== bucket) {
      return false;
    }
    return true;
  });
  return orderedColors(matched);
}

function topPalette(colors, count) {
  if (count <= 0) {
    return [];
  }
  return orderedColors(colors).slice(0, count);
}

function bucketHistogram(colors) {
  const histogram = new Array(16).fill(0);
  for (const color of colors) {
    histogram[color.bucket] += 1;
  }
  return histogram;
}

module.exports = {
  swatchOrder,
  orderedColors,
  filterColors,
  topPalette,
  bucketHistogram,
};

"use strict";

// Aggregate statistics: luma, channel means, extremes, checksum and report lines.

const CHECKSUM_MOD = 1000009;

function luma(red, green, blue) {
  return Math.floor((red * 299 + green * 587 + blue * 114) / 1000);
}

function channelSums(image) {
  let sumR = 0;
  let sumG = 0;
  let sumB = 0;
  for (let idx = 0; idx < image.count; idx += 1) {
    const base = idx * 3;
    sumR += image.pixels[base];
    sumG += image.pixels[base + 1];
    sumB += image.pixels[base + 2];
  }
  return [sumR, sumG, sumB];
}

function channelMeans(image) {
  const sums = channelSums(image);
  return [
    Math.floor(sums[0] / image.count),
    Math.floor(sums[1] / image.count),
    Math.floor(sums[2] / image.count),
  ];
}

function meanLuma(image) {
  let total = 0;
  for (let idx = 0; idx < image.count; idx += 1) {
    const base = idx * 3;
    total += luma(image.pixels[base], image.pixels[base + 1], image.pixels[base + 2]);
  }
  return Math.floor(total / image.count);
}

function lumExtremes(image) {
  let low = 256;
  let high = -1;
  for (let idx = 0; idx < image.count; idx += 1) {
    const base = idx * 3;
    const tone = luma(image.pixels[base], image.pixels[base + 1], image.pixels[base + 2]);
    if (tone < low) {
      low = tone;
    }
    if (tone > high) {
      high = tone;
    }
  }
  return [low, high];
}

function checksum(image) {
  let acc = 0;
  const total = image.count * 3;
  for (let idx = 0; idx < total; idx += 1) {
    acc = (acc + (idx + 1) * image.pixels[idx]) % CHECKSUM_MOD;
  }
  return acc;
}

function previewLine(image) {
  const means = channelMeans(image);
  const ext = lumExtremes(image);
  const fields = [
    "OK PREVIEW",
    image.ident,
    String(image.width),
    String(image.height),
    String(means[0]),
    String(means[1]),
    String(means[2]),
    String(meanLuma(image)),
    String(ext[0]),
    String(ext[1]),
    String(checksum(image)),
  ];
  return fields.join(" ");
}

module.exports = {
  CHECKSUM_MOD: CHECKSUM_MOD,
  luma: luma,
  channelSums: channelSums,
  channelMeans: channelMeans,
  meanLuma: meanLuma,
  lumExtremes: lumExtremes,
  checksum: checksum,
  previewLine: previewLine,
};

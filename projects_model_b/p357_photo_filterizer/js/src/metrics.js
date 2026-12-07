"use strict";

const { compareIds } = require("./search");
const { scoreOf } = require("./domain");

function meanBp(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor((total * 100) / values.length);
}

function percentile(values, rank) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const index = Math.floor(((ordered.length - 1) * rank) / 100);
  return ordered[index];
}

function median(values) {
  return percentile(values, 50);
}

function topFilter(counts) {
  let bestName = "none";
  let bestCount = -1;
  const names = Object.keys(counts).sort(compareIds);
  for (const name of names) {
    const count = counts[name];
    if (count > bestCount) {
      bestName = name;
      bestCount = count;
    }
  }
  return bestName;
}

function formatPhoto(photo) {
  return `PHOTO id=${photo.photoId} filter=${photo.filterName} intensity=${photo.intensity} pixels=${photo.pixels} score=${scoreOf(photo)} revisions=${photo.revisions}`;
}

function formatResults(photos) {
  const lines = [`RESULT count=${photos.length}`];
  for (const photo of photos) {
    lines.push(formatPhoto(photo));
  }
  return lines;
}

function formatRanking(photos) {
  const lines = [`RANKED count=${photos.length}`];
  for (let index = 0; index < photos.length; index += 1) {
    const photo = photos[index];
    lines.push(`RANK rank=${index + 1} id=${photo.photoId} score=${scoreOf(photo)} revisions=${photo.revisions}`);
  }
  return lines;
}

function renderReport(registry, journal) {
  const photos = registry.all();
  const intensities = photos.map((photo) => photo.intensity);
  return (
    `REPORT photos=${photos.length} edited=${registry.getEditCount()} rollbacks=${registry.getRollbackCount()} ` +
    `mean_intensity_bp=${meanBp(intensities)} median_intensity=${median(intensities)} ` +
    `p90_intensity=${percentile(intensities, 90)} total_pixels=${registry.totalPixels()} ` +
    `top_filter=${topFilter(registry.filterCounts())} history=${journal.totalDepth()}`
  );
}

module.exports = { meanBp, percentile, median, topFilter, formatPhoto, formatResults, formatRanking, renderReport };

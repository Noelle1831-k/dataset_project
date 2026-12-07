const { imageStats } = require("./analytics");

const METRICS = ["luma", "contrast", "color"];

function metricSupported(name) {
  return METRICS.includes(name);
}

function rankValue(image, metric) {
  const stats = imageStats(image);
  if (metric === "luma") {
    return stats.avgL;
  }
  if (metric === "contrast") {
    return stats.maxL - stats.minL;
  }
  const high = Math.max(stats.avgR, stats.avgG, stats.avgB);
  const low = Math.min(stats.avgR, stats.avgG, stats.avgB);
  return high - low;
}

function compareIds(a, b) {
  if (a < b) {
    return -1;
  }
  return a > b ? 1 : 0;
}

function topLines(images, k, metric) {
  const entries = images.map((image) => [rankValue(image, metric), image.iid]);
  entries.sort((left, right) => (right[0] - left[0]) || compareIds(left[1], right[1]));
  const limit = Math.min(k, entries.length);
  const lines = [`TOP ${limit}`];
  for (let index = 0; index < limit; index += 1) {
    lines.push(`RANK ${index + 1} ${entries[index][1]} ${entries[index][0]}`);
  }
  return lines;
}

module.exports = { metricSupported, rankValue, topLines };

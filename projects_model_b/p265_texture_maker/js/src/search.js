const { edgeError, checksum } = require("./domain");

const METRICS = ["mean", "max", "edge", "area", "checksum"];

function histogram(texture) {
  const bands = [0, 0, 0, 0];
  for (const value of texture.grid) bands[Math.floor(value / 64)] += 1;
  return bands;
}

function metricValue(texture, metric) {
  let total = 0;
  for (const value of texture.grid) total += value;
  if (metric === "mean") return Math.floor(total * 100 / texture.grid.length);
  if (metric === "max") return Math.max(...texture.grid);
  if (metric === "edge") return edgeError(texture);
  if (metric === "area") return texture.width * texture.height;
  return checksum(texture);
}

function leaderboard(textures, metric, limit) {
  const rows = textures.map((texture) => ({ value: metricValue(texture, metric), ident: texture.ident }));
  rows.sort((left, right) => {
    if (right.value !== left.value) return right.value - left.value;
    if (left.ident < right.ident) return -1;
    return left.ident > right.ident ? 1 : 0;
  });
  return rows.slice(0, limit);
}

function parseMetric(text, allowed) {
  const value = text.toLowerCase();
  return allowed.includes(value) ? value : null;
}

module.exports = { METRICS, histogram, metricValue, leaderboard, parseMetric };

const { edgeError, checksum } = require("./domain");
const { histogram, leaderboard } = require("./search");

function statistics(texture) {
  const ordered = texture.grid.slice().sort((left, right) => left - right);
  const count = ordered.length;
  let total = 0;
  for (const value of ordered) total += value;
  const meanBp = Math.floor(total * 100 / count);
  const median = count % 2 === 0
    ? Math.floor((ordered[count / 2 - 1] + ordered[count / 2]) / 2)
    : ordered[Math.floor(count / 2)];
  const p90Index = Math.floor((90 * count + 99) / 100) - 1;
  const p90 = ordered[Math.max(0, Math.min(count - 1, p90Index))];
  return { count, total, min: ordered[0], max: ordered[count - 1], meanBp, median, p90,
    edge: edgeError(texture), checksum: checksum(texture), bands: histogram(texture) };
}

function reportLines(texture, historyDepth) {
  const stats = statistics(texture);
  return [
    `REPORT ${texture.ident}`,
    `SIZE ${texture.width} ${texture.height}`,
    `MIN ${stats.min}`,
    `MAX ${stats.max}`,
    `MEAN_BP ${stats.meanBp}`,
    `MEDIAN ${stats.median}`,
    `P90 ${stats.p90}`,
    `EDGE_ERR ${stats.edge}`,
    `SUM ${stats.total}`,
    `CHECKSUM ${stats.checksum}`,
    `BANDS ${stats.bands.join(" ")}`,
    `HISTORY ${historyDepth}`,
    "END",
  ];
}

function leaderboardLines(textures, metric, limit) {
  const rows = leaderboard(textures, metric, limit);
  const output = [`LEADERBOARD ${metric} ${rows.length}`];
  rows.forEach((row, index) => output.push(`${index + 1} ${row.ident} ${row.value}`));
  output.push("END");
  return output;
}

module.exports = { statistics, reportLines, leaderboardLines };

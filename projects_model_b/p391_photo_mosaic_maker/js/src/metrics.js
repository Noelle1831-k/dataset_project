// Statistical rollups and canonical line formatters.
const domain = require("./domain");

function percentile(values, pct) {
  const n = values.length;
  if (n === 0) {
    return 0;
  }
  return values[Math.floor((n - 1) * pct / 100)];
}

function median(values) {
  const n = values.length;
  if (n === 0) {
    return 0;
  }
  if (n % 2 === 1) {
    return values[Math.floor(n / 2)];
  }
  return Math.floor((values[n / 2 - 1] + values[n / 2]) / 2);
}

function collectStats(registry, mosaic) {
  const deltas = [];
  let fitTotal = 0;
  for (let index = 0; index < mosaic.cells.length; index += 1) {
    const tid = mosaic.cells[index];
    if (tid === null) {
      continue;
    }
    const tile = registry.tile(tid);
    const target = domain.cellTarget(mosaic.cols, mosaic.rows, index);
    deltas.push(domain.deltaRgb(target, domain.tileRgb(tile)));
    fitTotal += domain.fitBp(mosaic.mode, target, domain.tileRgb(tile));
  }
  deltas.sort((left, right) => left - right);
  return { deltas, fitTotal, filled: deltas.length };
}

function computeReport(registry, mosaic) {
  const stats = collectStats(registry, mosaic);
  const cells = mosaic.cells.length;
  const coverage = Math.floor(stats.filled * 10000 / cells);
  let mean = 0;
  let avgFit = 0;
  if (stats.filled > 0) {
    let total = 0;
    stats.deltas.forEach((value) => {
      total += value;
    });
    mean = Math.floor(total / stats.filled);
    avgFit = Math.floor(stats.fitTotal / stats.filled);
  }
  const score = Math.floor(avgFit * coverage / 10000);
  return {
    mid: mosaic.mid,
    cells,
    filled: stats.filled,
    coverage,
    mode: domain.MODE_NAMES[mosaic.mode],
    mean,
    p50: median(stats.deltas),
    p90: percentile(stats.deltas, 90),
    score,
  };
}

function formatReport(report) {
  return "REPORT mid=" + report.mid + " cells=" + report.cells +
    " filled=" + report.filled + " coverage_bp=" + report.coverage +
    " mode=" + report.mode + " mean_delta=" + report.mean +
    " p50_delta=" + report.p50 + " p90_delta=" + report.p90 +
    " score=" + report.score;
}

function formatFilter(hits, totalTiles) {
  const lines = ["OK FILTER count=" + hits.length + " tiles=" + totalTiles];
  hits.forEach((hit) => {
    lines.push("TILE tid=" + hit.tid + " dist=" + hit.dist +
      " stock=" + hit.stock);
  });
  return lines;
}

module.exports = {
  percentile, median, collectStats, computeReport, formatReport, formatFilter,
};

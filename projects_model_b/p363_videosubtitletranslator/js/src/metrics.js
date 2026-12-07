'use strict';

function renderRow(project) {
  return `ROW id=${project.pid} fmt=${project.fmt} status=${project.status} `
    + `cues=${project.cues} chars=${project.chars} cost=${project.cost} `
    + `coverage=${project.coverage}`;
}

function renderProject(project) {
  return `STAT id=${project.pid} cues=${project.cues} chars=${project.chars} `
    + `cost=${project.cost} coverage=${project.coverage} rev=${project.rev} `
    + `status=${project.status} segs=${project.segs}`;
}

function medianOf(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const size = ordered.length;
  if (size % 2 === 1) return ordered[Math.floor(size / 2)];
  return Math.floor((ordered[size / 2 - 1] + ordered[size / 2]) / 2);
}

function percentile(values, pct) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const idx = Math.floor(((ordered.length - 1) * pct) / 100);
  return ordered[idx];
}

function renderTotals(registry) {
  const { count, cues, chars, cost } = registry.totals();
  const costs = registry.allSorted().map((p) => p.cost);
  const mean = count ? Math.floor(cost / count) : 0;
  let outliers = 0;
  for (const value of costs) {
    if (count && value > 2 * mean) outliers += 1;
  }
  return `STAT count=${count} cues=${cues} chars=${chars} cost=${cost} `
    + `mean=${mean} median=${medianOf(costs)} p90=${percentile(costs, 90)} `
    + `outliers=${outliers}`;
}

module.exports = { renderRow, renderProject, medianOf, percentile, renderTotals };

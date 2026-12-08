"use strict";

const { areaBps } = require("./domain");
const { topPlacements } = require("./search");

function density(coverage) {
  if (coverage >= 10000) {
    return "SATURATED";
  }
  if (coverage >= 5000) {
    return "DENSE";
  }
  if (coverage >= 1000) {
    return "NORMAL";
  }
  if (coverage > 0) {
    return "SPARSE";
  }
  return "EMPTY";
}

function totalBps(placements) {
  let total = 0;
  for (const placement of placements) {
    total += areaBps(placement);
  }
  return total;
}

function meanBps(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function medianBps(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function outliers(values, mean) {
  let total = 0;
  for (const value of values) {
    if (value > mean * 3) {
      total += 1;
    }
  }
  return total;
}

function renderMotif(motif) {
  return `MOTIF id=${motif.ident} kind=${motif.kind} w=${motif.width} `
    + `h=${motif.height} ink=${motif.ink} area=${motif.area}`;
}

function reportLines(panel, topK) {
  const values = panel.placements.map((placement) => areaBps(placement));
  const total = totalBps(panel.placements);
  const panelArea = panel.width * panel.height;
  const coverage = Math.floor(total / panelArea);
  const mean = meanBps(values);
  const ranked = topPlacements(panel.placements, topK);
  const lines = [`OK REPORT panel=${panel.name} w=${panel.width} h=${panel.height} `
    + `placements=${values.length} area_bps=${total} coverage_bps=${coverage} `
    + `density=${density(coverage)} mean_area_bps=${mean} `
    + `median_area_bps=${medianBps(values)} outliers=${outliers(values, mean)} `
    + `top_n=${ranked.length}`];
  for (let index = 0; index < ranked.length; index += 1) {
    const placement = ranked[index];
    const share = total === 0 ? 0 : Math.floor((areaBps(placement) * 10000) / total);
    lines.push(`TOP rank=${index + 1} slot=${placement.slot} motif=${placement.motif} `
      + `area_bps=${areaBps(placement)} share_bps=${share}`);
  }
  return lines;
}

module.exports = { density, totalBps, meanBps, medianBps, outliers, renderMotif, reportLines };

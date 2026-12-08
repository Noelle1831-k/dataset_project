"use strict";

function evaluateMetrics(registry) {
  function projectLine(ident) {
    const item = registry.get(ident);
    if (item === undefined) {
      return null;
    }
    return `PROJECT id=${item.ident} title=${item.title} width=${item.width} `
      + `height=${item.height} style=${item.style} filter=${item.filterName} `
      + `state=${item.state} revision=${item.revision} renders=${item.renders} `
      + `score=${item.score} checksum=${item.checksum}`;
  }

  function summaryLine() {
    const items = registry.ordered();
    const total = items.length;
    if (total === 0) {
      return null;
    }
    const ready = items.filter((item) => item.state === "READY").length;
    const areas = items.map((item) => item.width * item.height).sort((a, b) => a - b);
    const widthTotal = items.reduce((sum, item) => sum + item.width, 0);
    const heightTotal = items.reduce((sum, item) => sum + item.height, 0);
    const scoreTotal = items.reduce((sum, item) => sum + item.score, 0);
    const scoreMax = Math.max(...items.map((item) => item.score));
    const middle = Math.floor(total / 2);
    const median = total % 2 === 0
      ? Math.floor((areas[middle - 1] + areas[middle]) / 2)
      : areas[middle];
    const p90Index = Math.floor((9 * total + 9) / 10) - 1;
    const areaTotal = areas.reduce((sum, value) => sum + value, 0);
    return `SUMMARY count=${total} ready=${ready} draft=${total - ready} `
      + `area_total=${areaTotal} width_avg=${Math.floor(widthTotal / total)} `
      + `height_avg=${Math.floor(heightTotal / total)} `
      + `score_avg=${Math.floor(scoreTotal / total)} area_median=${median} `
      + `area_p90=${areas[p90Index]} score_max=${scoreMax}`;
  }

  return { projectLine, summaryLine };
}

module.exports = { evaluateMetrics };

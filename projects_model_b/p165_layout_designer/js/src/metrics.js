"use strict";

const { countOverlaps } = require("./search");

function createMetrics(registry) {
  function itemReport(element) {
    const perimeter = 2 * (element.w + element.h);
    return `REPORT id=${element.eid} area=${element.w * element.h} perimeter=${perimeter}`;
  }

  function summaryReport() {
    const elements = registry.all();
    if (elements.length === 0) {
      return "REPORT count=0 area_total=0 area_mean=0 area_median=0 " +
        "area_p90=0 bbox_w=0 bbox_h=0 overlaps=0 occupancy_bp=0";
    }
    const areas = elements.map((item) => item.w * item.h).sort((a, b) => a - b);
    const count = areas.length;
    const total = areas.reduce((sum, value) => sum + value, 0);
    let median = areas[Math.floor(count / 2)];
    if (count % 2 === 0) {
      median = Math.floor((areas[count / 2 - 1] + areas[count / 2]) / 2);
    }
    const rank = Math.floor((9 * count + 9) / 10);
    const p90 = areas[rank - 1];
    const bbox = registry.bounds();
    const overlaps = countOverlaps(elements);
    const occupancy = Math.floor((total * 10000) / 1000000);
    return `REPORT count=${count} area_total=${total} area_mean=${Math.floor(total / count)} ` +
      `area_median=${median} area_p90=${p90} bbox_w=${bbox.w} bbox_h=${bbox.h} ` +
      `overlaps=${overlaps} occupancy_bp=${occupancy}`;
  }

  return { itemReport, summaryReport };
}

function renderFilter(elements) {
  const lines = elements.map((item) => `ROW id=${item.eid} kind=${item.kind} x=${item.x} ` +
    `y=${item.y} w=${item.w} h=${item.h} layer=${item.layer} area=${item.w * item.h}`);
  lines.push(`COUNT n=${elements.length}`);
  return lines;
}

module.exports = { createMetrics, renderFilter };

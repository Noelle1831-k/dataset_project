"use strict";
// Integer statistical rollups and the canonical output formatters.
const { ink, stateName } = require("./domain");

function metricValue(image, field) {
  if (field === "w") return image.width;
  if (field === "h") return image.height;
  if (field === "rev") return image.revision;
  return ink(image);
}

function renderRow(image) {
  return `ROW id=${image.id} w=${image.width} h=${image.height} ` +
    `rev=${image.revision} ink=${ink(image)} state=${stateName(image)}`;
}

function createMetrics(registry) {
  function inspect(image) {
    return `IMAGE id=${image.id} state=${stateName(image)} w=${image.width} ` +
      `h=${image.height} bg=${image.bg} bright=${image.bright} ` +
      `contrast=${image.contrast} rot=${image.rotation} ` +
      `filter=${image.filterName} texts=${image.texts} textlen=${image.textlen} ` +
      `shapes=${image.shapes} area=${image.area} ink=${ink(image)} ` +
      `rev=${image.revision} hash=${image.checksum}`;
  }

  function stats() {
    const images = registry.allItems();
    const active = registry.activeItems();
    const total = images.length;
    const totalActive = active.length;
    const removed = total - totalActive;
    const widths = images.map((image) => image.width).sort((left, right) => left - right);
    let widthSum = 0;
    let revisionSum = 0;
    let maxRevision = 0;
    for (const image of images) {
      widthSum += image.width;
      revisionSum += image.revision;
      maxRevision = Math.max(maxRevision, image.revision);
    }
    const meanWidth = total === 0 ? 0 : Math.floor(widthSum / total);
    const medianWidth = total === 0 ? 0 : widths[Math.floor((total - 1) / 2)];
    const p90Width = total === 0 ? 0 : widths[Math.floor(((total - 1) * 90) / 100)];
    const meanRevision = total === 0 ? 0 : Math.floor(revisionSum / total);
    let inksum = 0;
    for (const image of active) inksum += ink(image);
    const meanInk = totalActive === 0 ? 0 : Math.floor(inksum / totalActive);
    let outliers = 0;
    for (const image of active) {
      if (ink(image) > meanInk) outliers += 1;
    }
    const filters = Object.keys(registry.filterCounts()).length;
    return `STATS total=${total} active=${totalActive} removed=${removed} ` +
      `mean_w=${meanWidth} median_w=${medianWidth} p90_w=${p90Width} ` +
      `mean_rev=${meanRevision} max_rev=${maxRevision} inksum=${inksum} ` +
      `outliers=${outliers} filters=${filters}`;
  }

  return { inspect, stats };
}

module.exports = { metricValue, renderRow, createMetrics };

// Statistical rollups and canonical output formatters.
const { CliError } = require("./lexer");
const { areaOf } = require("./domain");

function formatElement(entry) {
  return "ELEM id=" + entry.id + " kind=" + entry.kind + " x=" + entry.x +
    " y=" + entry.y + " w=" + entry.w + " h=" + entry.h + " layer=" + entry.layer +
    " style=" + entry.style + " label=" + entry.label + " area=" + areaOf(entry);
}

function median(areas) {
  const middle = Math.floor(areas.length / 2);
  if (areas.length % 2 === 1) return areas[middle];
  return Math.floor((areas[middle - 1] + areas[middle]) / 2);
}

function percentile(areas, percent) {
  let index = Math.floor((percent * areas.length + 99) / 100) - 1;
  if (index < 0) index = 0;
  if (index >= areas.length) index = areas.length - 1;
  return areas[index];
}

function computeStats(registry, grid) {
  const items = registry.all();
  const areas = items.map(areaOf).sort((a, b) => a - b);
  const total = areas.reduce((sum, value) => sum + value, 0);
  const lines = ["COUNT total=" + items.length + " capacity=" + (grid.cols * grid.rows)];
  if (areas.length === 0) {
    lines.push("AREA total=0 mean=0 median=0 p90=0");
  } else {
    lines.push("AREA total=" + total + " mean=" + Math.floor(total / areas.length) +
      " median=" + median(areas) + " p90=" + percentile(areas, 90));
  }
  const counts = registry.kindCounts();
  lines.push("KIND shape=" + counts.shape + " icon=" + counts.icon +
    " image=" + counts.image + " label=" + counts.label);
  const layers = Object.keys(registry.layerCounts()).map(Number).sort((a, b) => a - b);
  for (const layer of layers) {
    lines.push("LAYER layer=" + layer + " count=" + registry.layerCounts()[layer]);
  }
  lines.push("GRID cols=" + grid.cols + " rows=" + grid.rows + " cell=" + grid.cell + " gap=" + grid.gap);
  const ranked = items.slice().sort((a, b) => {
    const diff = areaOf(b) - areaOf(a);
    return diff !== 0 ? diff : (a.id < b.id ? -1 : 1);
  }).slice(0, 5);
  ranked.forEach((entry, index) => {
    lines.push("TOP rank=" + (index + 1) + " id=" + entry.id + " area=" + areaOf(entry));
  });
  return lines;
}

function formatRollback(result) {
  return "OK ROLLBACK applied=" + result.applied + " depth=" + result.depth;
}

function requireStatFields(fields) {
  if (Object.keys(fields).length !== 0) throw new CliError("ARG");
}

module.exports = { formatElement, computeStats, formatRollback, requireStatFields, median, percentile };

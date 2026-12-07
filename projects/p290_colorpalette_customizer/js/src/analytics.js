const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");

function statsText(palette) {
  const colors = palette.colors;
  if (colors.length === 0) {
    return "STATS 0 0 0 0 0 0 -1 NONE";
  }
  let totalR = 0;
  let totalG = 0;
  let totalB = 0;
  let totalLum = 0;
  const unique = new Set();
  for (let index = 0; index < colors.length; index += 1) {
    const color = colors[index];
    totalR += color.r;
    totalG += color.g;
    totalB += color.b;
    totalLum += query.luminance(color);
    unique.add(color.r + "," + color.g + "," + color.b);
  }
  const count = colors.length;
  const avgR = Math.floor(totalR / count);
  const avgG = Math.floor(totalG / count);
  const avgB = Math.floor(totalB / count);
  const avgLum = Math.floor(totalLum / count);
  const ordered = ranking.ranked(colors, 0, 255);
  const best = ordered[0];
  const bestHex = parser.formatHex(best.color.r, best.color.g, best.color.b);
  return "STATS " + count + " " + avgR + " " + avgG + " " + avgB + " " + avgLum + " " + unique.size + " " + best.index + " " + bestHex;
}

module.exports = { statsText };

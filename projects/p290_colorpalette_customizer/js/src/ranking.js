const parser = require("./parser");
const query = require("./query");

function ranked(colors, low, high) {
  const selected = query.filterRange(colors, low, high);
  selected.sort((left, right) => {
    const difference = query.luminance(right.color) - query.luminance(left.color);
    if (difference !== 0) {
      return difference;
    }
    return left.index - right.index;
  });
  return selected;
}

function rankText(palette, requested, low, high) {
  const selected = ranked(palette.colors, low, high);
  if (selected.length === 0 || requested === 0) {
    return "RANK NONE";
  }
  const limit = Math.min(requested, selected.length);
  const lines = [];
  let place = 0;
  while (place < limit) {
    const item = selected[place];
    const lum = query.luminance(item.color);
    const hexCode = parser.formatHex(item.color.r, item.color.g, item.color.b);
    lines.push("RANK " + (place + 1) + " " + item.index + " " + hexCode + " " + lum);
    place += 1;
  }
  return lines.join("\n");
}

module.exports = { ranked, rankText };

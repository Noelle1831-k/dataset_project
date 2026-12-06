"use strict";

const parser = require("./parser");
const query = require("./query");
const store = require("./store");

function complement(packed) {
  const red = 255 - parser.channel(packed, 16);
  const green = 255 - parser.channel(packed, 8);
  const blue = 255 - parser.channel(packed, 0);
  return parser.packColor(red, green, blue);
}

function renderPalette(verb, ident, rows, invert) {
  const lines = [verb + " " + ident + " " + rows.length];
  for (let i = 0; i < rows.length; i += 1) {
    const row = rows[i];
    let packed = parser.packColor(row.red, row.green, row.blue);
    if (invert) {
      packed = complement(packed);
    }
    lines.push(parser.hexText(packed) + " " + row.count);
  }
  return lines;
}

function statsLine(image, colors) {
  const filled = colors.length;
  if (filled === 0) {
    return "STATS " + image.ident + " 0 0 0 0 0 -1 -1 0";
  }
  const sums = query.channelTotals(colors);
  const distinct = query.distinctCount(colors);
  const range = query.luminanceRange(colors);
  const bins = query.occupiedBins(colors);
  return "STATS " + image.ident + " " + filled + " " + distinct + " " +
    Math.floor(sums[0] / filled) + " " + Math.floor(sums[1] / filled) + " " +
    Math.floor(sums[2] / filled) + " " + range[0] + " " + range[1] + " " + bins;
}

function cmdStats(state, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const ident = parser.parseId(args[0]);
  if (ident === null) {
    return ["ERR ARG"];
  }
  const image = store.findImage(state, ident);
  if (image === null) {
    return ["ERR ID"];
  }
  return [statsLine(image, query.iterColors(image))];
}

module.exports = {
  complement,
  renderPalette,
  statsLine,
  cmdStats,
};

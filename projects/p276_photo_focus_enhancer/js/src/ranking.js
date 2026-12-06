"use strict";

function focusScore(image) {
  let total = 0;
  const width = image.w;
  const height = image.h;
  for (let y = 0; y < height; y += 1) {
    for (let x = 0; x < width; x += 1) {
      const index = y * width + x;
      if (x + 1 < width) {
        total += Math.abs(image.pixels[index] - image.pixels[index + 1]);
      }
      if (y + 1 < height) {
        total += Math.abs(image.pixels[index] - image.pixels[index + width]);
      }
    }
  }
  return total;
}

function rankRows(store, limit) {
  const rows = [];
  for (const ident of store.ids()) {
    const image = store.get(ident);
    let total = 0;
    for (const value of image.pixels) {
      total += value;
    }
    rows.push({ ident: ident, focus: focusScore(image), total: total });
  }
  rows.sort((a, b) => {
    if (a.focus !== b.focus) {
      return b.focus - a.focus;
    }
    if (a.ident < b.ident) {
      return -1;
    }
    if (a.ident > b.ident) {
      return 1;
    }
    return 0;
  });
  return rows.slice(0, limit);
}

function rankImages(store, limit) {
  if (limit < 1 || limit > 1000) {
    return "ERR K";
  }
  const rows = rankRows(store, limit);
  const lines = [];
  let position = 1;
  for (const row of rows) {
    lines.push("RANK " + position + " " + row.ident + " " + row.focus + " " + row.total);
    position += 1;
  }
  lines.push("END " + rows.length);
  return lines.join("\n");
}

module.exports = { focusScore, rankRows, rankImages };

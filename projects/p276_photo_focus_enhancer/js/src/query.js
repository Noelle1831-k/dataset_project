"use strict";

function scanPixels(image, low, high) {
  const found = [];
  for (let y = 0; y < image.h; y += 1) {
    for (let x = 0; x < image.w; x += 1) {
      const value = image.pixels[y * image.w + x];
      if (value < low) {
        continue;
      }
      if (value > high) {
        continue;
      }
      found.push({ x: x, y: y, value: value });
    }
  }
  return found;
}

function scanRange(store, ident, low, high) {
  const image = store.get(ident);
  if (image === undefined) {
    return "ERR NO_IMAGE";
  }
  if (low < 0 || low > 255 || high < 0 || high > 255 || low > high) {
    return "ERR RANGE";
  }
  const found = scanPixels(image, low, high);
  const lines = [];
  for (const pixel of found) {
    lines.push("P " + pixel.x + " " + pixel.y + " " + pixel.value);
  }
  lines.push("END " + found.length);
  return lines.join("\n");
}

module.exports = { scanPixels, scanRange };

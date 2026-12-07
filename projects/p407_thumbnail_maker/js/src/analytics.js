"use strict";

const parser = require("./parser");
const store = require("./store");
const history = require("./history");

const GRID = 32;
const CELLS = GRID * GRID;
const MOD = 1000000007;

function luminance(color) {
  return Math.floor((299 * color[0] + 587 * color[1] + 114 * color[2]) / 1000);
}

function coverageUnits(asset) {
  const mask = new Array(CELLS).fill(0);
  for (const layer of asset.layers) {
    let x0 = Math.floor((layer.x * GRID) / asset.width);
    let x1 = Math.floor(((layer.x + layer.w) * GRID) / asset.width);
    let y0 = Math.floor((layer.y * GRID) / asset.height);
    let y1 = Math.floor(((layer.y + layer.h) * GRID) / asset.height);
    if (x1 <= x0) {
      x1 = Math.min(GRID, x0 + 1);
    }
    if (y1 <= y0) {
      y1 = Math.min(GRID, y0 + 1);
    }
    for (let py = y0; py < y1; py += 1) {
      const base = py * GRID;
      for (let px = x0; px < x1; px += 1) {
        mask[base + px] = 1;
      }
    }
  }
  return mask.reduce((total, value) => total + value, 0);
}

function assetScore(asset) {
  const covered = coverageUnits(asset);
  const coverage = Math.floor((covered * 10000) / CELLS);
  let low = luminance(asset.bg);
  let high = low;
  for (const layer of asset.layers) {
    const value = luminance(layer.color);
    low = Math.min(low, value);
    high = Math.max(high, value);
  }
  let textCount = 0;
  let shapeCount = 0;
  let labelTotal = 0;
  for (const layer of asset.layers) {
    if (layer.kind === "text") {
      textCount += 1;
      labelTotal += layer.label.length;
    } else {
      shapeCount += 1;
    }
  }
  const detail = Math.min(300, textCount * 55 + shapeCount * 25 + labelTotal * 8);
  const a = asset.width * 9;
  const b = asset.height * 16;
  const ratio = Math.floor((Math.abs(a - b) * 1000) / Math.max(a, b));
  const balance = Math.floor(Math.abs(coverage - 4000) / 8);
  const bonus = Math.min(35, asset.filters * 7);
  const score = 480 + (high - low) * 2 + detail
    - Math.floor(ratio / 3) - Math.floor(balance / 2) + bonus;
  return Math.max(0, Math.min(1000, score));
}

function preview(asset) {
  const pixels = new Array(CELLS);
  for (let index = 0; index < CELLS; index += 1) {
    pixels[index] = [asset.bg[0], asset.bg[1], asset.bg[2]];
  }
  for (const layer of asset.layers) {
    let x0 = Math.floor((layer.x * GRID) / asset.width);
    let x1 = Math.floor(((layer.x + layer.w) * GRID) / asset.width);
    let y0 = Math.floor((layer.y * GRID) / asset.height);
    let y1 = Math.floor(((layer.y + layer.h) * GRID) / asset.height);
    if (x1 <= x0) {
      x1 = Math.min(GRID, x0 + 1);
    }
    if (y1 <= y0) {
      y1 = Math.min(GRID, y0 + 1);
    }
    let shift = 0;
    if (layer.kind === "text") {
      for (const ch of layer.label) {
        shift = (shift * 31 + ch.charCodeAt(0)) % 251;
      }
      shift = (shift % 17) - 8;
    }
    const color = layer.color;
    for (let py = y0; py < y1; py += 1) {
      for (let px = x0; px < x1; px += 1) {
        const jitter = ((px + py) % 3) - 1;
        const r = Math.max(0, Math.min(255, color[0] + shift + jitter));
        const g = Math.max(0, Math.min(255, color[1] + shift + jitter));
        const b = Math.max(0, Math.min(255, color[2] + shift + jitter));
        pixels[py * GRID + px] = [r, g, b];
      }
    }
  }
  return pixels;
}

function quantized(pixels) {
  return pixels.map((rgb) => ((rgb[0] >> 4) << 8)
    | ((rgb[1] >> 4) << 4) | (rgb[2] >> 4));
}

function exportValues(asset, fmt) {
  const codes = quantized(preview(asset));
  let runs = 1;
  for (let index = 1; index < CELLS; index += 1) {
    if (codes[index] !== codes[index - 1]) {
      runs += 1;
    }
  }
  const payload = runs * 5 + Math.floor(CELLS / 4);
  let labelTotal = 0;
  for (const layer of asset.layers) {
    labelTotal += layer.label === null ? 0 : layer.label.length;
  }
  let size = 0;
  if (fmt === "png") {
    size = 200 + payload + labelTotal * 11 + asset.layers.length * 7;
  } else if (fmt === "jpg") {
    size = 120 + Math.floor(payload / 2) + asset.layers.length * 13 + asset.filters * 9;
  } else {
    size = 100 + Math.floor((payload * 3) / 4) + labelTotal * 5 + asset.filters * 11;
  }
  let checksum = 17;
  for (let index = 0; index < CELLS; index += 1) {
    checksum = (checksum * 131 + codes[index] * 7 + index * 3) % MOD;
  }
  const salts = { png: 0, jpg: 11, webp: 29 };
  checksum = (checksum + salts[fmt] * 1000003) % MOD;
  return [size, checksum];
}

function cmdExport(state, tokens) {
  if (tokens.length !== 3) {
    return "ERR SYNTAX";
  }
  const asset = store.getAsset(state, tokens[1]);
  if (asset === null) {
    return "ERR NOTFOUND";
  }
  const fmt = parser.parseFormat(tokens[2]);
  if (fmt === null) {
    return "ERR FORMAT";
  }
  const [size, checksum] = exportValues(asset, fmt);
  history.recordState(state);
  asset.last_format = fmt;
  asset.exports += 1;
  return `EXPORTED ${asset.id} ${fmt} ${size} ${checksum}`;
}

function statsReport(state) {
  const assets = state.assets;
  let totalArea = 0;
  let totalLayers = 0;
  let totalExports = 0;
  const scores = [];
  const counts = { png: 0, jpg: 0, webp: 0 };
  for (const asset of assets) {
    totalArea += asset.width * asset.height;
    totalLayers += asset.layers.length;
    totalExports += asset.exports;
    scores.push(assetScore(asset));
    if (asset.exports > 0) {
      counts[asset.last_format] += 1;
    }
  }
  if (assets.length === 0) {
    return "STATS assets=0 layers=0 area=0 avg=0 median=0 top=- exports=0 png=0 jpg=0 webp=0";
  }
  scores.sort((left, right) => left - right);
  const avg = Math.floor(scores.reduce((sum, value) => sum + value, 0) / scores.length);
  const median = scores[Math.floor(scores.length / 2)];
  let best = assets[0];
  let bestScore = assetScore(best);
  for (const asset of assets.slice(1)) {
    const value = assetScore(asset);
    if (value > bestScore || (value === bestScore && asset.id < best.id)) {
      best = asset;
      bestScore = value;
    }
  }
  return `STATS assets=${assets.length} layers=${totalLayers} area=${totalArea} `
    + `avg=${avg} median=${median} top=${best.id} exports=${totalExports} `
    + `png=${counts.png} jpg=${counts.jpg} webp=${counts.webp}`;
}

module.exports = {
  luminance, coverageUnits, assetScore, preview, quantized,
  exportValues, cmdExport, statsReport,
};

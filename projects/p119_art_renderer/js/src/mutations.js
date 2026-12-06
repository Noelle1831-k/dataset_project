"use strict";

const { clamp, isValidId, matchEnum, parseInRange, truncDiv } = require("./parser");
const { Layer, MAX_DIM, MAX_LAYERS, MAX_PIXELS, PALETTES } = require("./store");

const FILTERS = ["INVERT", "BLUR", "POSTER", "EDGE"];

function neighborAvg(pixels, w, h, x, y, radius) {
  let total = 0;
  let count = 0;
  let dy = -radius;
  while (dy <= radius) {
    const ny = y + dy;
    if (ny < 0 || ny >= h) {
      dy += 1;
      continue;
    }
    let dx = -radius;
    while (dx <= radius) {
      const nx = x + dx;
      if (nx < 0 || nx >= w) {
        dx += 1;
        continue;
      }
      total += pixels[ny * w + nx];
      count += 1;
      dx += 1;
    }
    dy += 1;
  }
  if (count === 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function filterTargets(layer, kind, strength) {
  const pixels = layer.pixels;
  const w = layer.w;
  const h = layer.h;
  const targets = [];
  if (kind === "INVERT") {
    for (const value of pixels) {
      targets.push(255 - value);
    }
  } else if (kind === "POSTER") {
    const levels = 2 + Math.floor(layer.texture / 2000);
    for (const value of pixels) {
      const bucket = Math.floor((value * levels) / 256);
      targets.push(truncDiv(bucket * 255, levels - 1));
    }
  } else if (kind === "EDGE") {
    for (let y = 0; y < h; y += 1) {
      const row = y * w;
      for (let x = 0; x < w; x += 1) {
        const center = pixels[row + x] * 4;
        let total = 0;
        total += y > 0 ? pixels[row - w + x] : pixels[row + x];
        total += y + 1 < h ? pixels[row + w + x] : pixels[row + x];
        total += x > 0 ? pixels[row + x - 1] : pixels[row + x];
        total += x + 1 < w ? pixels[row + x + 1] : pixels[row + x];
        targets.push(clamp(center > total ? center - total : total - center, 0, 255));
      }
    }
  } else {
    const radius = 1 + Math.floor(strength / 4000);
    for (let y = 0; y < h; y += 1) {
      for (let x = 0; x < w; x += 1) {
        targets.push(neighborAvg(pixels, w, h, x, y, radius));
      }
    }
  }
  return targets;
}

function handleCreate(store, args) {
  if (args.length !== 6) {
    return "ERR ARGS";
  }
  const lid = args[0];
  if (!isValidId(lid)) {
    return "ERR SYNTAX";
  }
  if (store.get(lid) !== null) {
    return "ERR ID_EXISTS";
  }
  if (store.size() >= MAX_LAYERS) {
    return "ERR LIMIT";
  }
  const width = parseInRange(args[1], 1, MAX_DIM);
  if (width.code !== null) {
    return "ERR " + width.code;
  }
  const height = parseInRange(args[2], 1, MAX_DIM);
  if (height.code !== null) {
    return "ERR " + height.code;
  }
  if (width.value * height.value > MAX_PIXELS) {
    return "ERR RANGE";
  }
  const base = parseInRange(args[3], 0, 255);
  if (base.code !== null) {
    return "ERR " + base.code;
  }
  const texture = parseInRange(args[4], 0, 10000);
  if (texture.code !== null) {
    return "ERR " + texture.code;
  }
  const stroke = parseInRange(args[5], 1, 32);
  if (stroke.code !== null) {
    return "ERR " + stroke.code;
  }
  store.record("absent", lid, null);
  store.insert(new Layer(lid, width.value, height.value, base.value, texture.value, stroke.value));
  return "OK CREATE " + lid;
}

function handleSet(store, args) {
  if (args.length !== 4) {
    return "ERR ARGS";
  }
  const layer = store.get(args[0]);
  if (layer === null) {
    return "ERR ID";
  }
  const x = parseInRange(args[1], 0, layer.w - 1);
  if (x.code !== null) {
    return "ERR " + x.code;
  }
  const y = parseInRange(args[2], 0, layer.h - 1);
  if (y.code !== null) {
    return "ERR " + y.code;
  }
  const color = parseInRange(args[3], 0, 255);
  if (color.code !== null) {
    return "ERR " + color.code;
  }
  store.record("layer", layer.lid, layer);
  layer.pixels[y.value * layer.w + x.value] = color.value;
  layer.edits += 1;
  return "OK SET " + layer.lid;
}

function handleFilter(store, args) {
  if (args.length !== 3) {
    return "ERR ARGS";
  }
  const layer = store.get(args[0]);
  if (layer === null) {
    return "ERR ID";
  }
  const kind = matchEnum(args[1], FILTERS);
  if (kind === null) {
    return "ERR VALUE";
  }
  const strength = parseInRange(args[2], 0, 10000);
  if (strength.code !== null) {
    return "ERR " + strength.code;
  }
  store.record("layer", layer.lid, layer);
  const targets = filterTargets(layer, kind, strength.value);
  for (let index = 0; index < targets.length; index += 1) {
    const current = layer.pixels[index];
    const blended = current + truncDiv((targets[index] - current) * strength.value, 10000);
    layer.pixels[index] = clamp(blended, 0, 255);
  }
  layer.texture = clamp(layer.texture + Math.floor(strength.value / 200), 0, 10000);
  layer.edits += 1;
  return "OK FILTER " + layer.lid + " " + kind;
}

function handlePalette(store, args) {
  if (args.length !== 2) {
    return "ERR ARGS";
  }
  const layer = store.get(args[0]);
  if (layer === null) {
    return "ERR ID";
  }
  const name = matchEnum(args[1], PALETTES);
  if (name === null) {
    return "ERR VALUE";
  }
  store.record("layer", layer.lid, layer);
  layer.palette = name;
  const pixels = layer.pixels;
  for (let index = 0; index < pixels.length; index += 1) {
    const value = pixels[index];
    if (name === "SEPIA") {
      pixels[index] = clamp(Math.floor((value * 10) / 11) + 23, 0, 255);
    } else if (name === "COOL") {
      pixels[index] = clamp(Math.floor((value * 4) / 5), 0, 255);
    } else if (name === "WARM") {
      pixels[index] = clamp(value + Math.floor((255 - value) / 4), 0, 255);
    }
  }
  return "OK PALETTE " + layer.lid + " " + name;
}

function handleDel(store, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const layer = store.get(args[0]);
  if (layer === null) {
    return "ERR ID";
  }
  store.record("layer", layer.lid, layer);
  store.drop(layer.lid);
  return "OK DEL " + layer.lid + " " + store.size();
}

module.exports = {
  FILTERS,
  neighborAvg,
  filterTargets,
  handleCreate,
  handleSet,
  handleFilter,
  handlePalette,
  handleDel,
};

"use strict";

const MAX_DIM = 256;
const MAX_BRUSH = 31;
const MAX_Z = 9999;
const MAX_LAYERS = 64;
const STATUS_ACTIVE = "active";

function validId(value) {
  return typeof value === "string" && value.length > 0 && value.length <= 12
    && /^[A-Za-z0-9_]+$/.test(value);
}

function createLayer(layerId, width, height, z) {
  return {
    layerId,
    width,
    height,
    z,
    strokes: 0,
    erases: 0,
    coverage: 0,
    status: STATUS_ACTIVE,
  };
}

function cloneLayer(layer) {
  return {
    layerId: layer.layerId,
    width: layer.width,
    height: layer.height,
    z: layer.z,
    strokes: layer.strokes,
    erases: layer.erases,
    coverage: layer.coverage,
    status: layer.status,
  };
}

function clipArea(x, y, width, height, size) {
  const half = Math.floor(size / 2);
  const left = x - half;
  const top = y - half;
  const right = left + size;
  const bottom = top + size;
  const x0 = Math.max(0, left);
  const x1 = Math.min(width, right);
  const y0 = Math.max(0, top);
  const y1 = Math.min(height, bottom);
  if (x1 <= x0 || y1 <= y0) return 0;
  return (x1 - x0) * (y1 - y0);
}

function inkFromArea(area, opacity) {
  return Math.floor((area * opacity) / 100);
}

module.exports = { MAX_DIM, MAX_BRUSH, MAX_Z, MAX_LAYERS, STATUS_ACTIVE,
  validId, createLayer, cloneLayer, clipArea, inkFromArea };

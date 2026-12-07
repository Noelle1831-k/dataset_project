"use strict";

const { MAX_BRUSH, MAX_LAYERS, MAX_Z, clipArea, cloneLayer, inkFromArea, createLayer } = require("./domain");

class OpsError extends Error {
  constructor(code) {
    super(code);
    this.name = "OpsError";
    this.code = code;
  }
}

function createEngine(registry, journal) {
  function create(layerId, width, height) {
    if (registry.has(layerId)) throw new OpsError("DUPLICATE");
    if (registry.count() >= MAX_LAYERS || registry.nextZ() > MAX_Z) throw new OpsError("ARG");
    const layer = createLayer(layerId, width, height, registry.nextZ());
    registry.add(layer);
    journal.record("CREATE", layerId, null);
    return "OK CREATE id=" + layerId + " z=" + layer.z;
  }

  function stroke(layerId, x, y, size, opacity) {
    const layer = registry.get(layerId);
    if (!layer) throw new OpsError("NOT_FOUND");
    if (x >= layer.width || y >= layer.height || size > MAX_BRUSH) throw new OpsError("ARG");
    const before = cloneLayer(layer);
    const area = clipArea(x, y, layer.width, layer.height, size);
    layer.coverage += inkFromArea(area, opacity);
    layer.strokes += 1;
    journal.record("STROKE", layerId, before);
    return "OK STROKE id=" + layerId + " coverage=" + layer.coverage;
  }

  function erase(layerId, x, y, size) {
    const layer = registry.get(layerId);
    if (!layer) throw new OpsError("NOT_FOUND");
    if (x >= layer.width || y >= layer.height || size > MAX_BRUSH) throw new OpsError("ARG");
    const before = cloneLayer(layer);
    const area = clipArea(x, y, layer.width, layer.height, size);
    layer.coverage = Math.max(0, layer.coverage - area);
    layer.erases += 1;
    journal.record("ERASE", layerId, before);
    return "OK ERASE id=" + layerId + " coverage=" + layer.coverage;
  }

  function reorder(layerId, z) {
    const layer = registry.get(layerId);
    if (!layer) throw new OpsError("NOT_FOUND");
    const before = cloneLayer(layer);
    layer.z = z;
    journal.record("REORDER", layerId, before);
    return "OK REORDER id=" + layerId + " z=" + z;
  }

  return { create, stroke, erase, reorder, registry };
}

module.exports = { OpsError, createEngine };

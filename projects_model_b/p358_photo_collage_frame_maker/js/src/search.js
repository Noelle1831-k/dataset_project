"use strict";
const { outerDims, visibleArea } = require("./domain");
const { FRAMES, decodeChoice, decodeField, decodeInt } = require("./lexer");

function renderItem(photo) {
  const [width, height] = outerDims(photo);
  return `ITEM id=${photo.id} frame=${photo.frame} placed=${photo.placed ? 1 : 0} layer=${photo.layer} `
    + `x=${photo.x} y=${photo.y} scale_bp=${photo.scale_bp} rot=${photo.rotation} `
    + `outer=${width}x${height} area=${visibleArea(photo)}`;
}

function parseFilter(args) {
  const params = {};
  const allowed = ["placed", "frame", "layer", "min_scale", "max_scale", "sort", "order", "limit"];
  for (const fragment of args) {
    const [key, raw] = decodeField(fragment);
    if (!key || !allowed.includes(key) || Object.prototype.hasOwnProperty.call(params, key)) return null;
    let value = null;
    if (key === "placed") value = decodeInt(raw, 0, 1);
    else if (key === "frame") value = decodeChoice(raw, FRAMES);
    else if (key === "layer") value = decodeInt(raw, 0, 9);
    else if (key === "min_scale" || key === "max_scale") value = decodeInt(raw, 1000, 20000);
    else if (key === "sort") value = ["id", "area", "scale", "layer"].includes(raw.toLowerCase()) ? raw.toLowerCase() : null;
    else if (key === "order") value = ["asc", "desc"].includes(raw.toLowerCase()) ? raw.toLowerCase() : null;
    else value = decodeInt(raw, 1, 128);
    if (value === null) return null;
    params[key] = value;
  }
  if (params.min_scale !== undefined && params.max_scale !== undefined && params.min_scale > params.max_scale) return null;
  return params;
}

function sortPhotos(photos, sortKey, descending) {
  const keyFn = {
    id: (photo) => photo.id,
    area: (photo) => visibleArea(photo),
    scale: (photo) => photo.scale_bp,
    layer: (photo) => photo.layer,
  }[sortKey];
  return photos.slice().sort((left, right) => {
    const a = keyFn(left);
    const b = keyFn(right);
    if (a !== b) {
      if (descending) return a > b ? -1 : 1;
      return a < b ? -1 : 1;
    }
    return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
  });
}

function runFilter(registry, args) {
  const params = parseFilter(args);
  if (!params) return { ok: false, lines: ["ERR BAD_ARGS"] };
  const selected = registry.ordered().filter((photo) => {
    if (params.placed !== undefined && (photo.placed ? 1 : 0) !== params.placed) return false;
    if (params.frame !== undefined && photo.frame !== params.frame) return false;
    if (params.layer !== undefined && photo.layer !== params.layer) return false;
    if (params.min_scale !== undefined && photo.scale_bp < params.min_scale) return false;
    if (params.max_scale !== undefined && photo.scale_bp > params.max_scale) return false;
    return true;
  });
  const total = selected.length;
  const sorted = sortPhotos(selected, params.sort || "id", params.order === "desc");
  const limited = params.limit === undefined ? sorted : sorted.slice(0, params.limit);
  return { ok: true, lines: [`FILTER count=${limited.length} total=${total}`, ...limited.map(renderItem)] };
}

module.exports = { parseFilter, sortPhotos, runFilter };

"use strict";

const storeModule = require("./store");

function normalizeTag(tag) {
  if (tag === undefined || tag === null || tag === "") {
    return "-";
  }
  return tag;
}

function tagOk(layer, tag) {
  if (tag === "-") {
    return true;
  }
  return layer.tag === tag;
}

function prefixOk(layer, prefix, field) {
  if (field === "id") {
    return storeModule.prefixMatch(layer.id, prefix);
  }
  return storeModule.prefixMatch(layer.tag, prefix);
}

function select(store, tag, prefix) {
  const wildcard = normalizeTag(tag);
  const out = [];
  const items = store.sortedAll();
  for (let i = 0; i < items.length; i += 1) {
    const layer = items[i];
    if (!tagOk(layer, wildcard)) {
      continue;
    }
    if (!storeModule.prefixMatch(layer.id, prefix)) {
      continue;
    }
    out.push(layer);
  }
  return out;
}

function selectByArea(store, minArea, maxArea) {
  const out = [];
  const items = store.sortedAll();
  for (let i = 0; i < items.length; i += 1) {
    const area = items[i].w * items[i].h;
    if (area < minArea) {
      continue;
    }
    if (area > maxArea) {
      continue;
    }
    out.push(items[i]);
  }
  return out;
}

function selectFlagged(store, minRev) {
  const out = [];
  let count = 0;
  const items = store.all();
  for (let i = 0; i < items.length; i += 1) {
    count += 1;
    if (items[i].rev < minRev) {
      continue;
    }
    out.push(items[i]);
  }
  return { rows: out, scanned: count };
}

function rowFields(layer) {
  return [layer.id, String(layer.w), String(layer.h), String(layer.pixels), String(layer.rev), layer.tag];
}

function fullFields(layer) {
  return [
    layer.id,
    String(layer.w),
    String(layer.h),
    String(layer.bright),
    String(layer.contrast),
    String(layer.pixels),
    String(layer.rev),
    layer.parent,
    layer.tag,
    String(layer.font),
    layer.shape,
    String(layer.angle),
  ];
}

function findDuplicates(store) {
  const seen = new Map();
  let dup = 0;
  const items = store.all();
  for (let i = 0; i < items.length; i += 1) {
    const layer = items[i];
    const key = String(layer.w) + "|" + String(layer.h) + "|" + layer.tag;
    if (seen.has(key)) {
      dup += 1;
    } else {
      seen.set(key, layer.id);
    }
  }
  return dup;
}

module.exports = {
  normalizeTag,
  tagOk,
  prefixOk,
  select,
  selectByArea,
  selectFlagged,
  rowFields,
  fullFields,
  findDuplicates,
};

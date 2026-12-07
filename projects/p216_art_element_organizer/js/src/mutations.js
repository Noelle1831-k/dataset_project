"use strict";

const { MAX_TAGS } = require("./parser");
const { Asset } = require("./store");

function addAsset(store, assetId, category, weight, tags) {
  if (store.has(assetId)) {
    return [false, "ERR DUP_ID"];
  }
  if (tags.length > MAX_TAGS) {
    return [false, "ERR RANGE"];
  }
  store.insert(new Asset(assetId, category, weight, tags));
  return [true, `OK ADD ${assetId} ${store.count()}`];
}

function updateAsset(store, assetId, category, weight, tags) {
  const asset = store.get(assetId);
  if (asset === undefined) {
    return [false, "ERR NO_ID"];
  }
  if (tags.length > MAX_TAGS) {
    return [false, "ERR RANGE"];
  }
  asset.category = category;
  asset.weight = weight;
  asset.tags = tags.slice();
  return [true, `OK UPDATE ${assetId}`];
}

function attachTag(store, assetId, tag) {
  const asset = store.get(assetId);
  if (asset === undefined) {
    return [false, "ERR NO_ID"];
  }
  if (asset.tags.includes(tag)) {
    return [false, "ERR DUP_TAG"];
  }
  if (asset.tags.length >= MAX_TAGS) {
    return [false, "ERR RANGE"];
  }
  asset.tags.push(tag);
  return [true, `OK TAG ${assetId} ${tag} ${asset.tags.length}`];
}

function removeAsset(store, assetId) {
  if (!store.has(assetId)) {
    return [false, "ERR NO_ID"];
  }
  store.remove(assetId);
  return [true, `OK REMOVE ${assetId} ${store.count()}`];
}

module.exports = { addAsset, updateAsset, attachTag, removeAsset };

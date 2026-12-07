"use strict";

const { MAX_ID_LEN, MAX_LABEL_LEN } = require("./parser");

class Asset {
  constructor(assetId, category, weight, tags) {
    this.assetId = assetId;
    this.category = category;
    this.weight = weight;
    this.tags = tags.slice();
  }

  clone() {
    return new Asset(this.assetId, this.category, this.weight, this.tags);
  }
}

class Store {
  constructor() {
    this.assets = {};
  }

  count() {
    return Object.keys(this.assets).length;
  }

  has(assetId) {
    return Object.prototype.hasOwnProperty.call(this.assets, assetId);
  }

  get(assetId) {
    return this.has(assetId) ? this.assets[assetId] : undefined;
  }

  insert(asset) {
    if (this.has(asset.assetId)) {
      return false;
    }
    this.assets[asset.assetId] = asset;
    return true;
  }

  remove(assetId) {
    if (!this.has(assetId)) {
      return false;
    }
    delete this.assets[assetId];
    return true;
  }

  ordered() {
    const keys = Object.keys(this.assets).sort();
    return keys.map((key) => this.assets[key]);
  }

  snapshot() {
    return this.ordered().map((asset) => asset.clone());
  }

  restore(records) {
    this.assets = {};
    for (const record of records) {
      const copy = record.clone();
      this.assets[copy.assetId] = copy;
    }
  }
}

function validateAssetId(assetId) {
  return typeof assetId === "string" && assetId.length >= 1 && assetId.length <= MAX_ID_LEN;
}

function validateCategory(category) {
  return typeof category === "string" && category.length >= 1 && category.length <= MAX_LABEL_LEN;
}

module.exports = { Asset, Store, validateAssetId, validateCategory };

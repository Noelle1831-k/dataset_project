"use strict";

const domain = require("./domain");

function createRegistry() {
  const assets = Object.create(null);

  function addAsset(asset) {
    assets[asset.assetId] = asset;
    return asset;
  }

  function find(assetId) {
    if (assetId === null || assetId === undefined) {
      return undefined;
    }
    return assets[assetId];
  }

  function removeAsset(assetId) {
    const asset = assets[assetId];
    if (asset === undefined) {
      return undefined;
    }
    delete assets[assetId];
    return asset;
  }

  function assetIds() {
    return Object.keys(assets).sort();
  }

  function countAssets() {
    return Object.keys(assets).length;
  }

  function countFindings() {
    let total = 0;
    const ids = assetIds();
    for (let i = 0; i < ids.length; i += 1) {
      total += Object.keys(assets[ids[i]].findings).length;
    }
    return total;
  }

  function countOpen() {
    let total = 0;
    const ids = assetIds();
    for (let i = 0; i < ids.length; i += 1) {
      total += domain.openRows(assets[ids[i]]).length;
    }
    return total;
  }

  function countClosed() {
    return countFindings() - countOpen();
  }

  function totalRisk() {
    let total = 0;
    const ids = assetIds();
    for (let i = 0; i < ids.length; i += 1) {
      total += domain.assetRisk(assets[ids[i]]);
    }
    return total;
  }

  function attach(assetId, finding) {
    const asset = find(assetId);
    if (asset === undefined) {
      return undefined;
    }
    asset.findings[finding.cve] = finding;
    return finding;
  }

  function detach(assetId, cve) {
    const asset = find(assetId);
    if (asset === undefined || asset.findings[cve] === undefined) {
      return undefined;
    }
    const row = asset.findings[cve];
    delete asset.findings[cve];
    return row;
  }

  return {
    addAsset,
    find,
    removeAsset,
    assetIds,
    countAssets,
    countFindings,
    countOpen,
    countClosed,
    totalRisk,
    attach,
    detach,
  };
}

module.exports = { createRegistry };

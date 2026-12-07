"use strict";

const domain = require("./domain");

function createRegistry() {
  return { assets: {}, clips: {}, order: [], nextClip: 1 };
}

function cloneRegistry(registry) {
  const copy = createRegistry();
  for (const key of Object.keys(registry.assets)) {
    copy.assets[key] = { ...registry.assets[key] };
  }
  for (const key of Object.keys(registry.clips)) {
    copy.clips[key] = { ...registry.clips[key] };
  }
  copy.order = registry.order.slice();
  copy.nextClip = registry.nextClip;
  return copy;
}

function assetCount(registry) {
  return Object.keys(registry.assets).length;
}

function clipCount(registry) {
  return Object.keys(registry.clips).length;
}

function addAsset(registry, asset) {
  if (registry.assets[asset.ident] !== undefined) {
    throw new domain.DomainError("EXISTS");
  }
  if (assetCount(registry) >= domain.MAX_ASSETS) {
    throw new domain.DomainError("FULL");
  }
  registry.assets[asset.ident] = asset;
}

function getAsset(registry, ident) {
  const asset = registry.assets[ident];
  if (asset === undefined) {
    throw new domain.DomainError("NOT_FOUND");
  }
  return asset;
}

function addClip(registry, asset, track, start, inMs, outMs, effect, strength, gain) {
  if (clipCount(registry) >= domain.MAX_CLIPS) {
    throw new domain.DomainError("FULL");
  }
  const ident = "c" + registry.nextClip;
  const clip = domain.createClip(ident, asset, track, start, inMs, outMs,
    effect, strength, gain);
  registry.nextClip += 1;
  registry.clips[ident] = clip;
  registry.order.push(ident);
  return clip;
}

function getClip(registry, ident) {
  const clip = registry.clips[ident];
  if (clip === undefined) {
    throw new domain.DomainError("NOT_FOUND");
  }
  return clip;
}

function replaceClip(registry, clip) {
  registry.clips[clip.ident] = clip;
}

function removeClip(registry, ident) {
  getClip(registry, ident);
  delete registry.clips[ident];
}

module.exports = {
  createRegistry, cloneRegistry, assetCount, clipCount, addAsset, getAsset,
  addClip, getClip, replaceClip, removeClip,
};

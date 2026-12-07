"use strict";

class Asset {
  constructor(aid, name, tier) {
    this.aid = aid;
    this.name = name;
    this.tier = tier;
  }
}

class Vuln {
  constructor(vid, aid, severity, scoreBp) {
    this.vid = vid;
    this.aid = aid;
    this.severity = severity;
    this.scoreBp = scoreBp;
    this.patched = 0;
  }
}

function compareId(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

class Store {
  constructor() {
    this.assets = new Map();
    this.vulns = new Map();
  }

  reset() {
    this.assets.clear();
    this.vulns.clear();
  }

  addAsset(asset) {
    if (this.assets.has(asset.aid)) {
      return false;
    }
    this.assets.set(asset.aid, asset);
    return true;
  }

  addVuln(vuln) {
    if (this.vulns.has(vuln.vid)) {
      return false;
    }
    this.vulns.set(vuln.vid, vuln);
    return true;
  }

  asset(aid) {
    return this.assets.get(aid);
  }

  vuln(vid) {
    return this.vulns.get(vid);
  }

  dropAsset(aid) {
    return this.assets.delete(aid);
  }

  dropVuln(vid) {
    return this.vulns.delete(vid);
  }

  assetIds() {
    const ids = Array.from(this.assets.keys());
    ids.sort(compareId);
    return ids;
  }

  vulnIds() {
    const ids = Array.from(this.vulns.keys());
    ids.sort(compareId);
    return ids;
  }

  assetCount() {
    return this.assets.size;
  }

  vulnCount() {
    return this.vulns.size;
  }
}

module.exports = { Asset, Vuln, Store, compareId };

"use strict";

const HISTORY_LIMIT = 100;

class Store {
  constructor() {
    this.legs = Object.create(null);
    this.history = [];
  }

  count() {
    return Object.keys(this.legs).length;
  }

  has(legId) {
    return Object.prototype.hasOwnProperty.call(this.legs, legId);
  }

  get(legId) {
    if (!this.has(legId)) {
      return null;
    }
    return this.legs[legId];
  }

  put(leg) {
    this.legs[leg.id] = leg;
  }

  drop(legId) {
    if (this.has(legId)) {
      delete this.legs[legId];
    }
  }

  ids() {
    return Object.keys(this.legs).sort();
  }

  allSorted() {
    return this.ids().map((legId) => this.legs[legId]);
  }
}

function cloneLeg(leg) {
  if (leg === null || leg === undefined) {
    return null;
  }
  return Object.assign({}, leg);
}

module.exports = { Store, cloneLeg, HISTORY_LIMIT };

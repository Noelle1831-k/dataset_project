"use strict";
// Domain entities and invariant validation.
const { InputError, requireKeys, intField, textField } = require("./lexer");

const MODES = ["bus", "rail", "taxi", "rideshare"];
const MAX_DISTANCE_M = 1000000;
const MAX_DURATION_S = 86400;
const MAX_MONEY = 100000000;
const MAX_DISCOUNT_BP = 9000;

class Provider {
  constructor(ident, mode, base, perKm, perMin, discountBp = 0) {
    this.ident = ident;
    this.mode = mode;
    this.base = base;
    this.perKm = perKm;
    this.perMin = perMin;
    this.discountBp = discountBp;
  }

  fare(distanceM, durationS) {
    let subtotal = this.base;
    subtotal += Math.floor((this.perKm * distanceM) / 1000);
    subtotal += Math.floor((this.perMin * durationS) / 60);
    return subtotal - Math.floor((subtotal * this.discountBp) / 10000);
  }
}

class Quote {
  constructor(route, provider, mode, fare, best) {
    this.route = route;
    this.provider = provider;
    this.mode = mode;
    this.fare = fare;
    this.best = best;
  }
}

function registration(pairs) {
  requireKeys(pairs, ["provider", "mode", "base", "km", "min"]);
  const ident = textField(pairs, "provider", 16);
  const mode = pairs.mode;
  if (!MODES.includes(mode)) throw new InputError("BAD_VALUE");
  const base = intField(pairs, "base", 0, MAX_MONEY);
  const perKm = intField(pairs, "km", 0, 10000);
  const perMin = intField(pairs, "min", 0, 10000);
  return new Provider(ident, mode, base, perKm, perMin);
}

function updateRequest(pairs) {
  requireKeys(pairs, ["provider", "discount"]);
  const ident = textField(pairs, "provider", 16);
  const discount = intField(pairs, "discount", 0, MAX_DISCOUNT_BP);
  return { ident, discount };
}

function quoteRequest(pairs) {
  requireKeys(pairs, ["route", "distance_m", "duration_s"]);
  const route = textField(pairs, "route", 24);
  const distance = intField(pairs, "distance_m", 1, MAX_DISTANCE_M);
  const duration = intField(pairs, "duration_s", 1, MAX_DURATION_S);
  return { route, distance, duration };
}

function filterRequest(pairs) {
  requireKeys(pairs, ["mode", "max_fare"]);
  const mode = pairs.mode;
  if (!MODES.includes(mode)) throw new InputError("BAD_VALUE");
  return { mode, maximum: intField(pairs, "max_fare", 0, MAX_MONEY) };
}

function kRequest(pairs) {
  requireKeys(pairs, ["k"]);
  return intField(pairs, "k", 1, 20);
}

function stepsRequest(pairs) {
  requireKeys(pairs, ["steps"]);
  return intField(pairs, "steps", 1, 1000);
}

module.exports = { MODES, Provider, Quote, registration, updateRequest,
  quoteRequest, filterRequest, kRequest, stepsRequest };

"use strict";

const { validCountry } = require("./parser");

const KIND_WEIGHTS = { landmark: 3, museum: 5, festival: 7, event: 11 };

function selectedSites(state, country) {
  if (country === null) {
    return state.siteList();
  }
  const picked = [];
  for (const site of state.siteList()) {
    if (site.country === country) {
      picked.push(site);
    }
  }
  return picked;
}

function etiquetteIndex(sites) {
  if (sites.length === 0) {
    return 0;
  }
  let weight = 0;
  for (const site of sites) {
    weight += KIND_WEIGHTS[site.kind];
  }
  return (weight * 13 + sites.length * 7) % 97;
}

function cmdStats(state, parts) {
  if (parts.length > 2) {
    return "ERR SYNTAX";
  }
  let country = null;
  if (parts.length === 2) {
    country = parts[1];
    if (!validCountry(country)) {
      return "ERR ARG";
    }
  }
  const sites = selectedSites(state, country);
  const count = sites.length;
  if (count === 0) {
    return "STATS n=0 avg=0 med=0 min=0 max=0 fee=0 dur=0 kinds=0 etq=0";
  }
  let totalRating = 0;
  let totalFee = 0;
  let totalDuration = 0;
  let lowest = sites[0].rating;
  let highest = sites[0].rating;
  const kinds = new Set();
  for (const site of sites) {
    const rating = site.rating;
    totalRating += rating;
    totalFee += site.fee;
    totalDuration += site.duration;
    kinds.add(site.kind);
    if (rating < lowest) {
      lowest = rating;
    }
    if (rating > highest) {
      highest = rating;
    }
  }
  const ratings = sites.map((site) => site.rating).sort((a, b) => a - b);
  const median = ratings[Math.floor((count - 1) / 2)];
  const average = Math.floor(totalRating / count);
  const etq = etiquetteIndex(sites);
  return "STATS n=" + count + " avg=" + average + " med=" + median +
    " min=" + lowest + " max=" + highest + " fee=" + totalFee +
    " dur=" + totalDuration + " kinds=" + kinds.size + " etq=" + etq;
}

module.exports = { KIND_WEIGHTS, selectedSites, etiquetteIndex, cmdStats };

"use strict";

const { alertCutoff, utilization } = require("./domain");
const { rejectExtra } = require("./lexer");

function meanBps(values) {
  let total = 0;
  for (const value of values) total += value;
  return values.length === 0 ? 0 : Math.floor(total / values.length);
}

function medianBps(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function peakAsset(assets) {
  let choice;
  let choiceUtil = -1;
  for (const asset of assets) {
    const util = utilization(asset);
    if (util > choiceUtil ||
        (util === choiceUtil && (choice === undefined || asset.ident < choice.ident))) {
      choice = asset;
      choiceUtil = util;
    }
  }
  return { choice, util: choice === undefined ? 0 : choiceUtil };
}

function handleReport(registry, journal, fields) {
  rejectExtra(fields, []);
  const assets = registry.sortedAssets();
  const { flow, capacity } = registry.totals();
  const utils = assets.map((asset) => utilization(asset));
  const peak = peakAsset(assets);
  const alerts = utils.filter((value) => value > alertCutoff(registry.mode)).length;
  const peakId = peak.choice === undefined ? "NONE" : peak.choice.ident;
  return [`REPORT tick=${registry.tick} cap=${registry.cap} mode=${registry.mode} ` +
    `assets=${assets.length} flow=${flow} capacity=${capacity} ` +
    `mean_util=${meanBps(utils)} median_util=${medianBps(utils)} ` +
    `peak=${peakId} peak_util=${peak.util} alerts=${alerts} ` +
    `history=${journal.size()}`];
}

module.exports = { meanBps, medianBps, peakAsset, handleReport };

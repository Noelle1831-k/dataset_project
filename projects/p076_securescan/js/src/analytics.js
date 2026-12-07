const { parseInteger } = require("./parser");

function scoreOf(asset) {
  return asset.risk * 10 + asset.threatPoints + asset.maxSeverity * 5 + asset.drift * 20;
}

function reportStats(store, args) {
  if (args.length !== 0) {
    return ["ERR ARG"];
  }
  const count = store.assetCount();
  let totalRisk = 0;
  let totalFindings = 0;
  let totalDrift = 0;
  let tampered = 0;
  let clean = 0;
  let maximum = 0;
  for (const asset of store.assets.values()) {
    totalRisk += asset.risk;
    totalFindings += asset.findings;
    totalDrift += asset.drift;
    if (asset.tampered === 1) {
      tampered += 1;
    }
    if (asset.findings === 0 && asset.drift === 0) {
      clean += 1;
    }
    if (asset.risk > maximum) {
      maximum = asset.risk;
    }
  }
  let average = 0;
  if (count > 0) {
    average = Math.floor(totalRisk / count);
  }
  const text =
    "STATS assets=" + String(count) +
    " findings=" + String(totalFindings) +
    " alerts=" + String(store.alerts.length) +
    " avgRisk=" + String(average) +
    " maxRisk=" + String(maximum) +
    " drift=" + String(totalDrift) +
    " tampered=" + String(tampered) +
    " clean=" + String(clean);
  return [text];
}

function reportAlerts(store, args) {
  if (args.length !== 1) {
    return ["ERR ARG"];
  }
  const limit = parseInteger(args[0], 0, 1000);
  if (limit === null) {
    return ["ERR ARG"];
  }
  const chosen = [];
  let index = store.alerts.length - 1;
  while (index >= 0 && chosen.length < limit) {
    chosen.push(store.alerts[index]);
    index -= 1;
  }
  const lines = ["ALERTS " + String(chosen.length)];
  for (const alert of chosen) {
    lines.push(
      "ALERT " + String(alert.alertId) + " " + alert.kind + " " +
      String(alert.assetId) + " " + String(alert.severity) + " " + alert.detail
    );
  }
  return lines;
}

function assetScoreMap(store) {
  const result = new Map();
  for (const asset of store.assets.values()) {
    result.set(asset.assetId, scoreOf(asset));
  }
  return result;
}

module.exports = { scoreOf, reportStats, reportAlerts, assetScoreMap };

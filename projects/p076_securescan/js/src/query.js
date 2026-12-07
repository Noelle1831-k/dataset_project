const { parseInteger, validKind } = require("./parser");
const { scoreOf } = require("./analytics");

function selectRange(store, kind, minimum, maximum) {
  const selected = [];
  for (const asset of store.assets.values()) {
    if (asset.kind === kind && asset.risk >= minimum && asset.risk <= maximum) {
      selected.push(asset);
    }
  }
  selected.sort((left, right) => left.assetId - right.assetId);
  return selected;
}

function reportRange(store, args) {
  if (args.length !== 3) {
    return ["ERR ARG"];
  }
  const minimum = parseInteger(args[1], 0, 100);
  const maximum = parseInteger(args[2], 0, 100);
  if (minimum === null || maximum === null || minimum > maximum || !validKind(args[0])) {
    return ["ERR ARG"];
  }
  const selected = selectRange(store, args[0], minimum, maximum);
  const lines = ["RANGE " + String(selected.length)];
  for (const asset of selected) {
    lines.push(
      "ITEM " + String(asset.assetId) + " " + asset.name + " " + asset.kind + " " +
      String(asset.risk) + " " + String(scoreOf(asset))
    );
  }
  return lines;
}

function matchingIds(store, kind, minimum, maximum) {
  const result = [];
  for (const asset of store.assets.values()) {
    if (asset.kind === kind && asset.risk >= minimum && asset.risk <= maximum) {
      result.push(asset.assetId);
    }
  }
  result.sort((left, right) => left - right);
  return result;
}

module.exports = { selectRange, reportRange, matchingIds };

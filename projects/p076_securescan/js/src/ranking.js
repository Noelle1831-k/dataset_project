const { parseInteger } = require("./parser");
const { scoreOf } = require("./analytics");

function rankedAssets(store, limit) {
  const ordered = Array.from(store.assets.values());
  ordered.sort((left, right) => {
    const scoreDiff = scoreOf(right) - scoreOf(left);
    if (scoreDiff !== 0) {
      return scoreDiff;
    }
    return left.assetId - right.assetId;
  });
  const chosen = [];
  let index = 0;
  while (index < ordered.length && index < limit) {
    chosen.push(ordered[index]);
    index += 1;
  }
  return chosen;
}

function reportTop(store, args) {
  if (args.length !== 1) {
    return ["ERR ARG"];
  }
  const limit = parseInteger(args[0], 0, 1000);
  if (limit === null) {
    return ["ERR ARG"];
  }
  const chosen = rankedAssets(store, limit);
  const lines = ["TOP " + String(chosen.length)];
  let position = 1;
  for (const asset of chosen) {
    lines.push(
      "RANK " + String(position) + " " + String(asset.assetId) + " " + asset.name + " " +
      String(scoreOf(asset)) + " " + String(asset.risk) + " " + String(asset.findings)
    );
    position += 1;
  }
  return lines;
}

function bestAssetId(store) {
  const chosen = rankedAssets(store, 1);
  if (chosen.length === 0) {
    return -1;
  }
  return chosen[0].assetId;
}

module.exports = { rankedAssets, reportTop, bestAssetId };

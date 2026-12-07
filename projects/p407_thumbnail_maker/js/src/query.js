"use strict";

const parser = require("./parser");
const store = require("./store");
const ranking = require("./ranking");
const analytics = require("./analytics");

function accepted(asset, wanted) {
  if (wanted === null) {
    return true;
  }
  return asset.exports > 0 && asset.last_format === wanted;
}

function collect(state, wanted) {
  return state.assets.filter((asset) => accepted(asset, wanted));
}

function formatLabel(asset) {
  return asset.exports === 0 ? "none" : asset.last_format;
}

function queryRank(state, tokens) {
  const count = parser.parseUint(tokens[2], 1, 12);
  if (count === null) {
    return "ERR RANGE";
  }
  let wanted = null;
  if (tokens.length === 4) {
    wanted = parser.parseFormat(tokens[3]);
    if (wanted === null) {
      return "ERR FORMAT";
    }
  }
  const rows = ranking.topAssets(state, count, wanted);
  const lines = [];
  let position = 1;
  for (const asset of rows) {
    const score = analytics.assetScore(asset);
    lines.push(`RANK ${position} ${asset.id} ${score} `
      + `${asset.width * asset.height} ${formatLabel(asset)}`);
    position += 1;
  }
  lines.push(`END ${rows.length}`);
  return lines.join("\n");
}

function queryList(state, tokens) {
  let wanted = null;
  if (tokens.length === 3) {
    wanted = parser.parseFormat(tokens[2]);
    if (wanted === null) {
      return "ERR FORMAT";
    }
  }
  const rows = ranking.orderAssets(collect(state, wanted));
  const lines = [`LIST ${rows.length}`];
  for (const asset of rows) {
    lines.push(`ITEM ${asset.id} ${asset.width} ${asset.height} `
      + `${asset.layers.length} ${formatLabel(asset)}`);
  }
  lines.push(`END ${rows.length}`);
  return lines.join("\n");
}

function runQuery(state, tokens) {
  if (tokens.length < 2) {
    return "ERR SYNTAX";
  }
  if (tokens[1] === "stats" && tokens.length === 2) {
    return analytics.statsReport(state);
  }
  if (tokens[1] === "rank") {
    if (tokens.length < 3 || tokens.length > 4) {
      return "ERR SYNTAX";
    }
    return queryRank(state, tokens);
  }
  if (tokens[1] === "list") {
    if (tokens.length > 3) {
      return "ERR SYNTAX";
    }
    return queryList(state, tokens);
  }
  return "ERR SYNTAX";
}

module.exports = { accepted, collect, formatLabel, queryRank, queryList, runQuery };

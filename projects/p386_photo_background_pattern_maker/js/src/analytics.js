"use strict";

const parser = require("./parser");
const query = require("./query");

function netArea(app, layer) {
  const pattern = query.patternArea(layer, app.w, app.h);
  const blocked = query.unionArea(query.elemsForLayer(app, layer.id));
  const value = pattern - blocked;
  if (value < 0) {
    return 0;
  }
  return value;
}

function layerScore(app, layer) {
  return Math.floor((netArea(app, layer) * layer.opacity) / 10000);
}

function totalNet(app) {
  let total = 0;
  for (const layer of app.layers) {
    total += netArea(app, layer);
  }
  return total;
}

function medianScore(app) {
  const scores = [];
  for (const layer of app.layers) {
    scores.push(layerScore(app, layer));
  }
  if (scores.length === 0) {
    return 0;
  }
  scores.sort((a, b) => a - b);
  const n = scores.length;
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return scores[mid];
  }
  return Math.floor((scores[mid - 1] + scores[mid]) / 2);
}

function feed(h, value) {
  return (h * 131 + value) % parser.MOD;
}

function digest(app) {
  let h = 7;
  h = feed(h, app.w);
  h = feed(h, app.h);
  for (const layer of app.layers) {
    h = feed(h, layer.id);
    h = feed(h, layer.style);
    h = feed(h, layer.color);
    h = feed(h, layer.size);
    h = feed(h, layer.opacity);
    h = feed(h, layer.repeat);
  }
  for (const elem of app.elems) {
    h = feed(h, elem.id);
    h = feed(h, elem.layer);
    h = feed(h, elem.x);
    h = feed(h, elem.y);
    h = feed(h, elem.w);
    h = feed(h, elem.h);
  }
  return h;
}

function reportLine(app) {
  const count = app.layers.length;
  const area = totalNet(app);
  const mean = count > 0 ? Math.floor(area / count) : 0;
  const maxw = query.maxElemWidth(app);
  const styles = query.styleCount(app);
  return `REPORT w=${app.w} h=${app.h} layers=${count} elems=${app.elems.length} area=${area} ` +
    `mean=${mean} median=${medianScore(app)} maxw=${maxw} styles=${styles} digest=${digest(app)}`;
}

function handleReport(app, toks) {
  if (toks.length !== 1) {
    return ["ERR SYNTAX"];
  }
  if (!app.active) {
    return ["ERR STATE"];
  }
  return [reportLine(app)];
}

module.exports = { netArea, layerScore, totalNet, medianScore, feed, digest, reportLine, handleReport };

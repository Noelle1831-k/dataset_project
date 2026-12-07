const { histogram, imageStats } = require("./analytics");
const { MAX_IMAGES, parseIntStrict, validId } = require("./parser");
const { metricSupported, topLines } = require("./ranking");

function statLine(image) {
  const stats = imageStats(image);
  return `STAT ${image.iid} pixels=${stats.n} avgR=${stats.avgR} avgG=${stats.avgG} ` +
    `avgB=${stats.avgB} avgL=${stats.avgL} medL=${stats.medL} minL=${stats.minL} ` +
    `maxL=${stats.maxL} check=${stats.check}`;
}

function histLine(image) {
  const bins = histogram(image);
  return `HIST ${image.iid} b0=${bins[0]} b1=${bins[1]} b2=${bins[2]} b3=${bins[3]} ` +
    `b4=${bins[4]} b5=${bins[5]} b6=${bins[6]} b7=${bins[7]}`;
}

function listLines(store) {
  const lines = [`LIST ${store.count()}`];
  for (const image of store.allImages()) {
    lines.push(`IMG ${image.iid} ${image.w} ${image.h} ${image.w * image.h}`);
  }
  return lines;
}

function execute(store, tokens) {
  if (tokens.length < 3) {
    return "ERR BAD_ARGS";
  }
  const target = tokens[1];
  if (target === "ALL") {
    if (tokens.length === 3 && tokens[2] === "LIST") {
      return listLines(store).join("\n");
    }
    if (tokens.length === 5 && tokens[2] === "TOP") {
      const k = parseIntStrict(tokens[3]);
      const metric = tokens[4];
      if (k === null) {
        return "ERR BAD_ARGS";
      }
      if (!metricSupported(metric)) {
        return "ERR METRIC";
      }
      if (k < 1 || k > MAX_IMAGES) {
        return "ERR RANGE";
      }
      return topLines(store.allImages(), k, metric).join("\n");
    }
    return "ERR BAD_ARGS";
  }
  if (!validId(target)) {
    return "ERR BAD_ID";
  }
  if (tokens.length !== 3) {
    return "ERR BAD_ARGS";
  }
  const image = store.get(target);
  if (image === null) {
    return "ERR NO_IMAGE";
  }
  if (tokens[2] === "STAT") {
    return statLine(image);
  }
  if (tokens[2] === "HIST") {
    return histLine(image);
  }
  return "ERR BAD_ARGS";
}

module.exports = { execute };

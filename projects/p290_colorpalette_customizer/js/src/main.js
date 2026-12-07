const fs = require("fs");
const parser = require("./parser");
const history = require("./history");
const ranking = require("./ranking");
const analytics = require("./analytics");
const mutations = require("./mutations");
const storeModule = require("./store");

function dispatch(store, tokens) {
  const command = parser.cleanLine(tokens[0]).toUpperCase();
  if (command === "QUIT") {
    return tokens.length === 1 ? null : "ERR ARGS";
  }
  if (command === "PAL") {
    if (tokens.length !== 3) {
      return "ERR ARGS";
    }
    return mutations.paletteCreate(store, tokens[1], tokens[2]);
  }
  if (command === "ADD") {
    if (tokens.length !== 3) {
      return "ERR ARGS";
    }
    return mutations.swatchAdd(store, tokens[1], tokens[2]);
  }
  if (command === "ADJUST") {
    if (tokens.length !== 6) {
      return "ERR ARGS";
    }
    return mutations.swatchAdjust(store, tokens[1], tokens[2], tokens[3], tokens[4], tokens[5]);
  }
  if (command === "MIX") {
    if (tokens.length !== 5) {
      return "ERR ARGS";
    }
    return mutations.swatchMix(store, tokens[1], tokens[2], tokens[3], tokens[4]);
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return "ERR ARGS";
    }
    if (!history.restore(store)) {
      return "ERR EMPTY";
    }
    const total = store.palettes.reduce((sum, palette) => sum + palette.colors.length, 0);
    return "OK UNDO " + total;
  }
  if (command === "RANK") {
    if (tokens.length !== 3 && tokens.length !== 5) {
      return "ERR ARGS";
    }
    const palette = storeModule.findPalette(store, tokens[1]);
    if (palette === null) {
      return "ERR NOTFOUND";
    }
    const count = parser.parseInteger(tokens[2]);
    if (count === null) {
      return "ERR SYNTAX";
    }
    if (!parser.inRange(count, 0, 64)) {
      return "ERR RANGE";
    }
    let low = 0;
    let high = 255;
    if (tokens.length === 5) {
      low = parser.parseInteger(tokens[3]);
      high = parser.parseInteger(tokens[4]);
      if (low === null || high === null) {
        return "ERR SYNTAX";
      }
      if (!parser.inRange(low, 0, 255) || !parser.inRange(high, 0, 255)) {
        return "ERR RANGE";
      }
      if (low > high) {
        return "ERR RANGE";
      }
    }
    return ranking.rankText(palette, count, low, high);
  }
  if (command === "STATS") {
    if (tokens.length !== 2) {
      return "ERR ARGS";
    }
    const palette = storeModule.findPalette(store, tokens[1]);
    if (palette === null) {
      return "ERR NOTFOUND";
    }
    return analytics.statsText(palette);
  }
  return "ERR UNKNOWN";
}

function main() {
  const store = storeModule.createStore();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    const line = parser.cleanLine(raw);
    if (line.length === 0) {
      continue;
    }
    const result = dispatch(store, parser.splitTokens(line));
    if (result === null) {
      break;
    }
    console.log(result);
  }
  return 0;
}

if (require.main === module) {
  main();
}

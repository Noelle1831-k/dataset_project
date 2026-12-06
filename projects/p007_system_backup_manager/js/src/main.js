"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const historyModule = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const { Vault } = require("./store");

class Engine {
  constructor() {
    this.vault = new Vault();
    this.history = new historyModule.History();
  }

  stats(tokens) {
    if (tokens.length !== 1) {
      return [parser.ERR_ARGS];
    }
    const vols = ranking.sortedVolumes(this.vault);
    const sums = analytics.vaultTotals(vols);
    const best = ranking.rankBest(vols);
    let bestId = "-";
    if (best !== null) {
      bestId = best.vid;
    }
    const lines = [
      "STATS volumes=" +
        vols.length +
        " snaps=" +
        this.vault.countSnaps() +
        " logical=" +
        sums.logical +
        " stored=" +
        sums.stored +
        " best=" +
        bestId,
    ];
    for (let i = 0; i < vols.length; i += 1) {
      lines.push(analytics.volumeLine(vols[i], best));
    }
    return lines;
  }

  dispatch(tokens) {
    const cmd = parser.commandOf(tokens);
    if (cmd === "CREATE") {
      return mutations.createVolume(this.vault, this.history, tokens);
    }
    if (cmd === "BACKUP") {
      return mutations.takeBackup(this.vault, this.history, tokens);
    }
    if (cmd === "SNAP") {
      return mutations.explicitSnap(this.vault, this.history, tokens);
    }
    if (cmd === "RESTORE") {
      return query.restoreSimulation(this.vault, tokens);
    }
    if (cmd === "UNDO") {
      if (tokens.length !== 1) {
        return [parser.ERR_ARGS];
      }
      return historyModule.undoLast(this.vault, this.history);
    }
    if (cmd === "LIST") {
      return query.listSnapshots(this.vault, tokens);
    }
    if (cmd === "STATS") {
      return this.stats(tokens);
    }
    return [parser.ERR_CMD];
  }

  handle(line) {
    const tokens = parser.splitTokens(line);
    if (tokens.length === 0) {
      return null;
    }
    const chunks = this.dispatch(tokens);
    if (chunks.length === 0) {
      return parser.ERR_ARGS;
    }
    return chunks.join("\n");
  }
}

function run(lines, engine) {
  for (let i = 0; i < lines.length; i += 1) {
    const line = lines[i].replace(/\r\n$/, "").replace(/\r$/, "");
    if (line.trim().length === 0) {
      continue;
    }
    const tokens = parser.splitTokens(line);
    if (tokens.length > 0 && tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    const result = engine.handle(line);
    if (result !== null) {
      process.stdout.write(result + "\n");
    }
  }
}

function main() {
  const engine = new Engine();
  const data = fs.readFileSync(0, "utf8");
  run(data.split("\n"), engine);
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { Engine, run, main };

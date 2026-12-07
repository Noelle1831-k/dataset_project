"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const historyModule = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const storeModule = require("./store");

class Engine {
  constructor() {
    this.store = new storeModule.Store();
    this.history = new historyModule.History();
  }

  doLoad(args) {
    const result = mutations.loadTrack(this.store, args);
    if (result[0] !== null) {
      return [result[0]];
    }
    const track = result[1];
    this.history.recordAdd(track);
    return ["OK LOAD " + track.id + " " + ranking.scoreOf(track)];
  }

  doSet(args) {
    const result = mutations.setTrack(this.store, args);
    if (result[0] !== null) {
      return [result[0]];
    }
    const payload = result[1];
    const oldValue = payload.track.field(payload.field);
    this.history.recordSet(payload.track, payload.field, oldValue);
    payload.track.setField(payload.field, payload.value);
    return ["OK SET " + payload.track.id + " " + payload.field + " " + payload.value];
  }

  doDel(args) {
    const result = mutations.deleteTrack(this.store, args);
    if (result[0] !== null) {
      return [result[0]];
    }
    const track = result[1];
    const removed = this.store.remove(track.id);
    if (removed !== null) {
      this.history.recordRemove(removed);
    }
    return ["OK DEL " + track.id];
  }

  doBlend(args) {
    const result = mutations.blendTracks(this.store, args);
    if (result[0] !== null) {
      return [result[0]];
    }
    const track = result[1];
    if (!this.store.put(track)) {
      return ["ERR LIMIT"];
    }
    this.history.recordAdd(track);
    return ["OK BLEND " + track.id + " " + track.bpm + " " + track.gain + " " + track.dur];
  }

  doList(args) {
    const result = query.parseRange(args);
    if (result[0] !== null) {
      return [result[0]];
    }
    const window = result[1];
    const tracks = query.scan(this.store, window[0], window[1]);
    return query.renderList(tracks);
  }

  doRank(args) {
    const parsed = ranking.parseK(args);
    if (!parsed[0]) {
      return ["ERR ARG"];
    }
    return ranking.renderRank(ranking.topK(this.store, parsed[1]));
  }

  doStats(args) {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return [analytics.statsLine(this.store)];
  }

  doUndo(args) {
    const steps = historyModule.parseSteps(args);
    if (steps === null) {
      return ["ERR ARG"];
    }
    const result = historyModule.undo(this.store, this.history, steps);
    if (result[0] !== null) {
      return [result[0]];
    }
    return ["OK UNDO " + result[1]];
  }

  dispatch(tokens) {
    const command = tokens[0];
    const args = tokens.slice(1);
    if (command === "LOAD") {
      return this.doLoad(args);
    }
    if (command === "SET") {
      return this.doSet(args);
    }
    if (command === "DEL") {
      return this.doDel(args);
    }
    if (command === "BLEND") {
      return this.doBlend(args);
    }
    if (command === "LIST") {
      return this.doList(args);
    }
    if (command === "RANK") {
      return this.doRank(args);
    }
    if (command === "STATS") {
      return this.doStats(args);
    }
    if (command === "UNDO") {
      return this.doUndo(args);
    }
    return ["ERR SYNTAX"];
  }

  run(text) {
    const lines = text.split(/\r?\n/);
    const output = [];
    for (let i = 0; i < lines.length; i += 1) {
      const tokens = parser.splitTokens(lines[i]);
      if (tokens.length === 0) {
        continue;
      }
      if (tokens[0] === "QUIT") {
        break;
      }
      const produced = this.dispatch(tokens);
      for (let j = 0; j < produced.length; j += 1) {
        output.push(produced[j]);
      }
    }
    if (output.length > 0) {
      process.stdout.write(output.join("\n") + "\n");
    }
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const engine = new Engine();
  engine.run(text);
}

main();

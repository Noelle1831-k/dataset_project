"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const parser = require("./parser");
const { History } = require("./history");
const { Store } = require("./store");

const COMMANDS = ["ADD", "SET", "DEL", "UNDO", "SHOW", "LIST", "RANK", "STAT", "HELP"];

class Engine {
  constructor() {
    this.store = new Store();
    this.history = new History();
    this.quitting = false;
  }

  emit(lines) {
    for (const line of lines) {
      console.log(line);
    }
  }

  runLine(raw) {
    const tokens = parser.tokenize(raw);
    if (tokens.length === 0) {
      return;
    }
    const { cmd, rest } = parser.parseCommand(tokens);
    if (cmd === "QUIT") {
      this.emit(["OK BYE"]);
      this.quitting = true;
      return;
    }
    const handler = this.route(cmd);
    if (handler === null) {
      this.emit(["ERR UNKNOWN_CMD"]);
      return;
    }
    handler.call(this, rest);
  }

  route(cmd) {
    switch (cmd) {
      case "ADD": return this.cmdAdd;
      case "SET": return this.cmdSet;
      case "DEL": return this.cmdDel;
      case "UNDO": return this.cmdUndo;
      case "SHOW": return this.cmdShow;
      case "LIST": return this.cmdList;
      case "RANK": return this.cmdRank;
      case "STAT": return this.cmdStat;
      case "HELP": return this.cmdHelp;
      default: return null;
    }
  }

  cmdAdd(rest) {
    const result = parser.validateTrackArgs(["ADD"].concat(rest));
    if (result.error !== null) {
      this.emit(["ERR " + result.error]);
      return;
    }
    const outcome = mutations.addTrack(this.store, this.history,
      result.pair.trackId, result.pair.features);
    if (!outcome.ok) {
      this.emit(["ERR " + outcome.payload]);
      return;
    }
    const track = outcome.payload;
    this.emit(["OK ADD " + track.trackId + " " + track.mood + " " + String(track.score)]);
  }

  cmdSet(rest) {
    const result = parser.validateTrackArgs(["SET"].concat(rest));
    if (result.error !== null) {
      this.emit(["ERR " + result.error]);
      return;
    }
    const outcome = mutations.setTrack(this.store, this.history,
      result.pair.trackId, result.pair.features);
    if (!outcome.ok) {
      this.emit(["ERR " + outcome.payload]);
      return;
    }
    const track = outcome.payload;
    this.emit(["OK SET " + track.trackId + " " + track.mood + " " + String(track.score)]);
  }

  cmdDel(rest) {
    if (rest.length !== 1) {
      this.emit(["ERR ARG_COUNT"]);
      return;
    }
    if (!parser.validId(rest[0])) {
      this.emit(["ERR BAD_ID"]);
      return;
    }
    const outcome = mutations.deleteTrack(this.store, this.history, rest[0]);
    if (!outcome.ok) {
      this.emit(["ERR NO_ID"]);
      return;
    }
    this.emit(["OK DEL " + outcome.payload]);
  }

  cmdUndo(rest) {
    if (rest.length !== 0) {
      this.emit(["ERR ARG_COUNT"]);
      return;
    }
    const entry = this.history.pop();
    if (entry === null) {
      this.emit(["ERR EMPTY_HISTORY"]);
      return;
    }
    mutations.applySnapshot(this.store, entry.trackId, entry.snapshot);
    this.emit(["OK UNDO " + entry.op + " " + entry.trackId]);
  }

  cmdShow(rest) {
    if (rest.length !== 1) {
      this.emit(["ERR ARG_COUNT"]);
      return;
    }
    if (!parser.validId(rest[0])) {
      this.emit(["ERR BAD_ID"]);
      return;
    }
    const track = this.store.get(rest[0]);
    if (track === null) {
      this.emit(["ERR NO_ID"]);
      return;
    }
    this.emit([query.formatShow(track)]);
  }

  cmdList(rest) {
    if (rest.length > 1) {
      this.emit(["ERR ARG_COUNT"]);
      return;
    }
    let mood = null;
    if (rest.length === 1) {
      mood = query.resolveMood(rest[0]);
      if (mood === null) {
        this.emit(["ERR BAD_MOOD"]);
        return;
      }
    }
    this.emit(query.formatList(this.store, mood, null));
  }

  cmdRank(rest) {
    if (rest.length < 1 || rest.length > 2) {
      this.emit(["ERR ARG_COUNT"]);
      return;
    }
    const k = parser.parseInteger(rest[0]);
    if (k === null || k < 1) {
      this.emit(["ERR BAD_K"]);
      return;
    }
    let mood = null;
    if (rest.length === 2) {
      mood = query.resolveMood(rest[1]);
      if (mood === null) {
        this.emit(["ERR BAD_MOOD"]);
        return;
      }
    }
    let tracks = this.store.allTracks();
    if (mood !== null) {
      tracks = query.filterByMood(tracks, mood);
    }
    const ranked = ranking.rankTracks(tracks, k);
    this.emit(ranking.formatRank(ranked.rows, ranked.actual));
  }

  cmdStat(rest) {
    if (rest.length !== 0) {
      this.emit(["ERR ARG_COUNT"]);
      return;
    }
    const stats = analytics.computeStats(this.store.allTracks());
    this.emit([analytics.formatStats(stats)]);
  }

  cmdHelp(rest) {
    if (rest.length !== 0) {
      this.emit(["ERR ARG_COUNT"]);
      return;
    }
    const lines = ["OK HELP " + String(COMMANDS.length)];
    for (const name of COMMANDS) {
      lines.push(name);
    }
    this.emit(lines);
  }
}

function main() {
  const engine = new Engine();
  let text = "";
  try {
    text = fs.readFileSync(0, "utf8");
  } catch (error) {
    text = "";
  }
  for (const raw of text.split("\n")) {
    const line = raw.replace(/\r$/, "");
    engine.runLine(line);
    if (engine.quitting) {
      break;
    }
  }
  return 0;
}

process.exitCode = main();

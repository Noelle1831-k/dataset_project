"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const store = require("./store");

const ERRORS = {
  ARG: "ERR ARG",
  UNKNOWN_COMMAND: "ERR UNKNOWN_COMMAND",
  NOT_INITIALIZED: "ERR NOT_INITIALIZED",
  UNKNOWN_PLAYER: "ERR UNKNOWN_PLAYER",
  DUPLICATE_PLAYER: "ERR DUPLICATE_PLAYER",
  NO_HISTORY: "ERR NO_HISTORY",
  TOO_MANY_PLAYERS: "ERR TOO_MANY_PLAYERS",
};

function emitError(code) {
  console.log(ERRORS[code] || "ERR ARG");
}

function run(text) {
  const state = new store.State();
  const lines = text.split(/\r?\n/);
  for (let lineIndex = 0; lineIndex < lines.length; lineIndex += 1) {
    const tokens = parser.tokenize(lines[lineIndex]);
    if (tokens.length === 0) {
      continue;
    }
    const command = tokens[0].toUpperCase();
    if (command === "QUIT") {
      if (tokens.length !== 1) {
        emitError("ARG");
        continue;
      }
      console.log("OK BYE");
      return;
    }
    if (command === "INIT") {
      if (tokens.length < 3) {
        emitError("ARG");
        continue;
      }
      const code = mutations.initGame(state, tokens[1], tokens.slice(2));
      if (code !== null) {
        emitError(code);
      } else {
        console.log("OK INIT " + state.game + " players=" + state.players.length);
      }
      continue;
    }
    if (command === "SCORE") {
      if (tokens.length !== 3) {
        emitError("ARG");
        continue;
      }
      const raw = parser.parseIntStrict(tokens[2], -1000, 1000);
      if (raw === null) {
        emitError("ARG");
        continue;
      }
      const code = mutations.scorePlayer(state, tokens[1], raw);
      if (code !== null) {
        emitError(code);
        continue;
      }
      const index = store.findPlayer(state, tokens[1]);
      const player = state.players[index];
      console.log(
        "OK SCORE " + player.name + " raw=" + raw + " applied=" + player.last +
        " total=" + player.total + " turn=" + state.turn
      );
    } else if (command === "RULE") {
      if (tokens.length === 2 && tokens[1].toUpperCase() === "OFF") {
        const code = mutations.clearRule(state);
        if (code !== null) {
          emitError(code);
        } else {
          console.log("OK RULE OFF threshold=0 bonus=0");
        }
        continue;
      }
      if (tokens.length !== 3) {
        emitError("ARG");
        continue;
      }
      const threshold = parser.parseIntStrict(tokens[1], -500, 500);
      const bonus = parser.parseIntStrict(tokens[2], -500, 500);
      if (threshold === null || bonus === null) {
        emitError("ARG");
        continue;
      }
      const code = mutations.setRule(state, threshold, bonus);
      if (code !== null) {
        emitError(code);
      } else {
        console.log("OK RULE ON threshold=" + threshold + " bonus=" + bonus);
      }
    } else if (command === "UNDO") {
      if (tokens.length > 2) {
        emitError("ARG");
        continue;
      }
      let count = 1;
      if (tokens.length === 2) {
        const parsed = parser.parseIntStrict(tokens[1], 1, 100);
        if (parsed === null) {
          emitError("ARG");
          continue;
        }
        count = parsed;
      }
      if (state.history.length === 0) {
        emitError("NO_HISTORY");
        continue;
      }
      const done = history.undoActions(state, count);
      console.log("OK UNDO " + done + " turn=" + state.turn);
    } else if (command === "RANK") {
      if (!state.initialized) {
        emitError("NOT_INITIALIZED");
        continue;
      }
      if (tokens.length > 2) {
        emitError("ARG");
        continue;
      }
      let limit = state.players.length;
      if (tokens.length === 2) {
        const parsed = parser.parseIntStrict(tokens[1], 1, 8);
        if (parsed === null) {
          emitError("ARG");
          continue;
        }
        limit = parsed;
      }
      const linesOut = query.leaderboardLines(state, limit);
      for (let index = 0; index < linesOut.length; index += 1) {
        console.log(linesOut[index]);
      }
    } else if (command === "QUERY") {
      if (!state.initialized) {
        emitError("NOT_INITIALIZED");
        continue;
      }
      if (tokens.length !== 2) {
        emitError("ARG");
        continue;
      }
      const report = query.queryPlayer(state, tokens[1]);
      if (report === null) {
        emitError("UNKNOWN_PLAYER");
      } else {
        console.log(report);
      }
    } else if (command === "STATS") {
      if (!state.initialized) {
        emitError("NOT_INITIALIZED");
      } else if (tokens.length !== 1) {
        emitError("ARG");
      } else {
        console.log(analytics.statsLine(state));
      }
    } else {
      emitError("UNKNOWN_COMMAND");
    }
  }
}

const input = fs.readFileSync(0, "utf8");
run(input);

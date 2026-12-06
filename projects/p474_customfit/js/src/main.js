"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const storelib = require("./store");

function emitError(output, code) {
  output.push("ERR " + code);
}

function runProfile(store, args, output) {
  const [spec, error] = parser.parseProfile(args);
  if (error !== null) {
    emitError(output, error);
    return;
  }
  const [uid, mutationError] = mutations.saveProfile(store, spec);
  if (mutationError !== null) {
    emitError(output, mutationError);
    return;
  }
  output.push("OK PROFILE " + uid);
}

function runAdd(store, args, output) {
  const [spec, error] = parser.parseAdd(args);
  if (error !== null) {
    emitError(output, error);
    return;
  }
  const [eid, mutationError] = mutations.addExercise(store, spec);
  if (mutationError !== null) {
    emitError(output, mutationError);
    return;
  }
  output.push("OK ADD " + eid);
}

function runPlan(store, args, output) {
  if (args.length !== 1) {
    emitError(output, "ARG_COUNT");
    return;
  }
  if (!parser.validId(args[0])) {
    emitError(output, "INVALID_ID");
    return;
  }
  const [profile, error] = storelib.requireProfile(store, args[0]);
  if (error !== null) {
    emitError(output, error);
    return;
  }
  const plan = ranking.planForProfile(store, args[0], profile);
  output.push("PLAN " + args[0] + " " + plan.items.length + " " + plan.total + " " + plan.restDays);
  for (const item of plan.items) {
    output.push("ITEM " + item.eid + " " + item.duration);
  }
  output.push("END");
}

function runLog(store, args, output) {
  const [spec, error] = parser.parseLog(args);
  if (error !== null) {
    emitError(output, error);
    return;
  }
  const [log, mutationError] = mutations.logSession(store, spec);
  if (mutationError !== null) {
    emitError(output, mutationError);
    return;
  }
  output.push("OK LOG " + log.uid + " " + log.eid + " " + log.day);
}

function runUndo(store, args, output) {
  if (args.length !== 0) {
    emitError(output, "ARG_COUNT");
    return;
  }
  const [kind, error] = history.undoLast(store);
  if (error !== null) {
    emitError(output, error);
    return;
  }
  output.push("OK UNDO " + kind);
}

function runList(store, args, output) {
  const [spec, error] = parser.parseQuery(args);
  if (error !== null) {
    emitError(output, error);
    return;
  }
  const [profile, profileError] = storelib.requireProfile(store, spec.uid);
  if (profileError !== null) {
    emitError(output, profileError);
    return;
  }
  const result = query.listSessions(store, profile.uid, spec.category);
  output.push("LIST " + spec.uid + " " + result.items.length + " " + result.total);
  for (const item of result.items) {
    output.push("ITEM " + item.day + " " + item.eid + " " + item.minutes);
  }
  output.push("END");
}

function runStats(store, args, output) {
  if (args.length !== 1) {
    emitError(output, "ARG_COUNT");
    return;
  }
  if (!parser.validId(args[0])) {
    emitError(output, "INVALID_ID");
    return;
  }
  const [profile, error] = storelib.requireProfile(store, args[0]);
  if (error !== null) {
    emitError(output, error);
    return;
  }
  const stats = analytics.computeStats(store, profile.uid);
  const header = "STATS " + stats.uid + " " + stats.sessions + " " + stats.total + " " +
    stats.average + " " + stats.streak + " " + stats.activeDays;
  output.push(header);
  output.push("CAT " + stats.categories.strength + " " + stats.categories.cardio + " " + stats.categories.mobility);
  output.push("FAV " + stats.favoriteEid + " " + stats.favoriteMinutes);
  output.push("END");
}

function dispatch(store, command, args, output) {
  if (command === "PROFILE") {
    runProfile(store, args, output);
  } else if (command === "ADD") {
    runAdd(store, args, output);
  } else if (command === "PLAN") {
    runPlan(store, args, output);
  } else if (command === "LOG") {
    runLog(store, args, output);
  } else if (command === "UNDO") {
    runUndo(store, args, output);
  } else if (command === "LIST") {
    runList(store, args, output);
  } else if (command === "STATS") {
    runStats(store, args, output);
  } else {
    emitError(output, "UNKNOWN_COMMAND");
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const store = storelib.makeStore();
  const output = [];
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    const tokens = parser.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    const command = tokens[0];
    const args = tokens.slice(1);
    if (command === "QUIT") {
      if (args.length === 0) {
        break;
      }
      emitError(output, "ARG_COUNT");
      continue;
    }
    dispatch(store, command, args, output);
  }
  const text = output.length > 0 ? output.join("\n") + "\n" : "";
  process.stdout.write(text);
}

main();

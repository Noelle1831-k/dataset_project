const fs = require("fs");
const parser = require("./parser");
const { Colony } = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const analytics = require("./analytics");

function emit(text) {
  console.log(text);
}

function run() {
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split(/\r?\n/);
  let colony = null;
  const undoStack = [];
  for (const raw of lines) {
    const { command, args } = parser.parseLine(raw);
    if (command === null) {
      continue;
    }
    if (command === "QUIT") {
      if (parser.requireArgs(args, 0)) {
        break;
      }
      emit("ERR ARG");
    } else if (command === "INIT") {
      if (!parser.requireArgs(args, 3)) {
        emit("ERR ARG");
        continue;
      }
      const planet = parser.validPlanet(args[0]);
      if (planet === null) {
        emit("ERR PLANET");
        continue;
      }
      const credits = parser.parseInteger(args[1], 0, 100000000);
      const alloys = parser.parseInteger(args[2], 0, 100000000);
      if (credits === null || alloys === null) {
        emit("ERR ARG");
        continue;
      }
      colony = new Colony(planet, credits, alloys);
      history.clearHistory(undoStack);
      emit(`INIT ${planet} turn=0 credits=${credits} alloys=${alloys} energy=30 food=20 pop=4 cap=4`);
    } else if (command === "BUILD") {
      if (!parser.requireArgs(args, 1)) {
        emit("ERR ARG");
        continue;
      }
      if (colony === null) {
        emit("ERR NO_INIT");
        continue;
      }
      const kind = parser.validType(args[0]);
      if (kind === null) {
        emit("ERR TYPE");
        continue;
      }
      emit(mutations.build(colony, kind, undoStack));
    } else if (command === "UPGRADE") {
      if (!parser.requireArgs(args, 1)) {
        emit("ERR ARG");
        continue;
      }
      if (colony === null) {
        emit("ERR NO_INIT");
        continue;
      }
      const id = parser.parseInteger(args[0], 1, 100000000);
      emit(id === null ? "ERR ARG" : mutations.upgrade(colony, id, undoStack));
    } else if (command === "DEMOLISH") {
      if (!parser.requireArgs(args, 1)) {
        emit("ERR ARG");
        continue;
      }
      if (colony === null) {
        emit("ERR NO_INIT");
        continue;
      }
      const id = parser.parseInteger(args[0], 1, 100000000);
      emit(id === null ? "ERR ARG" : mutations.demolish(colony, id, undoStack));
    } else if (command === "STEP") {
      if (!parser.requireArgs(args, 1)) {
        emit("ERR ARG");
        continue;
      }
      const ticks = parser.parseInteger(args[0], 1, 50);
      if (ticks === null) {
        emit("ERR TICKS");
        continue;
      }
      if (colony === null) {
        emit("ERR NO_INIT");
        continue;
      }
      emit(mutations.advance(colony, ticks, undoStack));
    } else if (command === "UNDO") {
      if (!parser.requireArgs(args, 0)) {
        emit("ERR ARG");
        continue;
      }
      if (colony === null) {
        emit("ERR NO_INIT");
        continue;
      }
      const previous = history.restoreSnapshot(undoStack);
      if (previous === null) {
        emit("ERR NO_UNDO");
        continue;
      }
      colony = previous;
      emit(history.undoResult(colony, undoStack));
    } else if (command === "REPORT") {
      if (args.length > 1) {
        emit("ERR ARG");
        continue;
      }
      if (colony === null) {
        emit("ERR NO_INIT");
        continue;
      }
      let kind = null;
      if (args.length === 1) {
        kind = parser.validType(args[0]);
        if (kind === null && args[0].toUpperCase() !== "ALL") {
          emit("ERR TYPE");
          continue;
        }
      }
      emit(analytics.renderReport(colony, kind));
    } else {
      emit("ERR CMD");
    }
  }
  return 0;
}

process.exitCode = run();

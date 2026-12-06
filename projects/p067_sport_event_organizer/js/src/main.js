const fs = require("fs");
const parser = require("./parser");
const { Store } = require("./store");
const mutations = require("./mutations");
const { History } = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function fail(code) {
  console.log("ERR " + code);
}

function handleAdd(fields, state, journal) {
  if (fields.length !== 6) {
    fail("SYNTAX");
    return;
  }
  const eventId = parser.parseInteger(fields[1]);
  const date = parser.parseInteger(fields[3]);
  const capacity = parser.parseInteger(fields[5]);
  if (eventId === null || date === null || capacity === null) {
    fail("SYNTAX");
    return;
  }
  if (!parser.validWord(fields[2]) || !parser.validWord(fields[4])) {
    fail("ARG");
    return;
  }
  if (!parser.inRange(eventId, 1, 999999) || !parser.inRange(date, 1, 99991231)) {
    fail("ARG");
    return;
  }
  if (!parser.inRange(capacity, 1, 1000)) {
    fail("ARG");
    return;
  }
  const code = mutations.addEvent(state, eventId, fields[2], date, fields[4], capacity);
  if (code !== null) {
    fail(code);
    return;
  }
  journal.recordAdd(eventId);
  console.log("OK");
}

function handleRegister(fields, state, journal) {
  if (fields.length !== 4) {
    fail("SYNTAX");
    return;
  }
  const eventId = parser.parseInteger(fields[1]);
  const teamId = parser.parseInteger(fields[2]);
  const players = parser.parseInteger(fields[3]);
  if (eventId === null || teamId === null || players === null) {
    fail("SYNTAX");
    return;
  }
  if (!parser.inRange(eventId, 1, 999999) || !parser.inRange(teamId, 1, 999999)) {
    fail("ARG");
    return;
  }
  if (!parser.inRange(players, 1, 100)) {
    fail("ARG");
    return;
  }
  const code = mutations.registerTeam(state, eventId, teamId, players);
  if (code !== null) {
    fail(code);
    return;
  }
  journal.recordRegister(eventId, teamId, players);
  console.log("OK");
}

function handleAssign(fields, state, journal) {
  if (fields.length !== 3) {
    fail("SYNTAX");
    return;
  }
  const eventId = parser.parseInteger(fields[1]);
  if (eventId === null) {
    fail("SYNTAX");
    return;
  }
  if (!parser.validWord(fields[2]) || !parser.inRange(eventId, 1, 999999)) {
    fail("ARG");
    return;
  }
  const code = mutations.assignReferee(state, eventId, fields[2]);
  if (code !== null) {
    fail(code);
    return;
  }
  journal.recordAssign(eventId);
  console.log("OK");
}

function handleResult(fields, state, journal) {
  if (fields.length !== 4) {
    fail("SYNTAX");
    return;
  }
  const eventId = parser.parseInteger(fields[1]);
  const home = parser.parseInteger(fields[2]);
  const away = parser.parseInteger(fields[3]);
  if (eventId === null || home === null || away === null) {
    fail("SYNTAX");
    return;
  }
  if (!parser.inRange(eventId, 1, 999999)) {
    fail("ARG");
    return;
  }
  if (!parser.inRange(home, 0, 1000) || !parser.inRange(away, 0, 1000)) {
    fail("ARG");
    return;
  }
  const code = mutations.recordResult(state, eventId, home, away);
  if (code !== null) {
    fail(code);
    return;
  }
  journal.recordResult(eventId);
  console.log("OK");
}

function handleRemove(fields, state, journal) {
  if (fields.length !== 2) {
    fail("SYNTAX");
    return;
  }
  const eventId = parser.parseInteger(fields[1]);
  if (eventId === null) {
    fail("SYNTAX");
    return;
  }
  if (!parser.inRange(eventId, 1, 999999)) {
    fail("ARG");
    return;
  }
  const result = mutations.removeEvent(state, eventId);
  if (result.code !== null) {
    fail(result.code);
    return;
  }
  journal.recordRemove(result.snapshot);
  console.log("OK");
}

function handleList(fields, state) {
  if (fields.length !== 2 && fields.length !== 3) {
    fail("SYNTAX");
    return;
  }
  const mode = fields[1].toUpperCase();
  let argument = null;
  if (mode === "ALL") {
    if (fields.length !== 2) {
      fail("SYNTAX");
      return;
    }
  } else if (mode === "SPORT" || mode === "DATE" || mode === "LOC") {
    if (fields.length !== 3) {
      fail("SYNTAX");
      return;
    }
    if (mode === "DATE") {
      argument = parser.parseInteger(fields[2]);
      if (argument === null) {
        fail("SYNTAX");
        return;
      }
      if (!parser.inRange(argument, 1, 99991231)) {
        fail("ARG");
        return;
      }
    } else {
      if (!parser.validWord(fields[2])) {
        fail("ARG");
        return;
      }
      argument = fields[2];
    }
  } else {
    fail("ARG");
    return;
  }
  let indices = query.filterEvents(state, mode, argument);
  indices = ranking.sortIndices(state, indices);
  console.log("LIST count=" + String(indices.length));
  query.printEvents(state, indices);
}

function runCommand(fields, state, journal) {
  const command = fields[0].toUpperCase();
  if (command === "ADD_EVENT") {
    handleAdd(fields, state, journal);
  } else if (command === "REGISTER") {
    handleRegister(fields, state, journal);
  } else if (command === "ASSIGN") {
    handleAssign(fields, state, journal);
  } else if (command === "RESULT") {
    handleResult(fields, state, journal);
  } else if (command === "REMOVE") {
    handleRemove(fields, state, journal);
  } else if (command === "LIST") {
    handleList(fields, state);
  } else if (command === "STATS") {
    if (fields.length !== 1) {
      fail("SYNTAX");
    } else {
      analytics.printStats(state);
    }
  } else if (command === "UNDO") {
    if (fields.length !== 1) {
      fail("SYNTAX");
    } else if (!journal.undo(state)) {
      fail("EMPTY");
    } else {
      console.log("OK");
    }
  } else {
    fail("UNKNOWN");
  }
}

function main() {
  const state = new Store();
  const journal = new History();
  let initialized = false;
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    const fields = parser.parseLine(line.trim());
    if (fields.length === 0) {
      continue;
    }
    const command = fields[0].toUpperCase();
    if (command === "QUIT") {
      if (fields.length === 1) {
        break;
      }
      fail("SYNTAX");
      continue;
    }
    if (command === "INIT") {
      if (fields.length !== 1) {
        fail("SYNTAX");
        continue;
      }
      state.reset();
      journal.clear();
      initialized = true;
      console.log("OK");
      continue;
    }
    if (!initialized) {
      fail("INIT");
      continue;
    }
    runCommand(fields, state, journal);
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

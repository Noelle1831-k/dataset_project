"use strict";

const fs = require("fs");
const { buildStats } = require("./analytics");
const { record, undo } = require("./history");
const { createTeam, recordMatch, releasePlayer, signPlayer, updatePlayer } = require("./mutations");
const { MAX_INT, parseUint, tokenize, validName, validRole } = require("./parser");
const { queryPlayers, queryStandings, queryTeam, queryTop } = require("./query");
const { MAX_OPS, State, resetRuntime } = require("./store");

function fail(code) {
  console.log(`ERR ${code}`);
}

function mutationAllowed(state, ops) {
  if (!state.initialized) {
    fail("NO_INIT");
    return false;
  }
  if (ops.length >= MAX_OPS) {
    fail("LIMIT");
    return false;
  }
  return true;
}

function doInit(state, ops, tokens) {
  if (tokens.length !== 3) {
    fail("ARG");
    return;
  }
  const budget = parseUint(tokens[1], MAX_INT);
  const cap = parseUint(tokens[2], MAX_INT);
  if (budget === null || cap === null) {
    fail("ARG");
    return;
  }
  state.budget = budget;
  state.baseBudget = budget;
  state.wageCap = cap;
  state.initialized = true;
  resetRuntime(state);
  ops.length = 0;
  console.log(`OK INIT budget=${budget} wage_cap=${cap}`);
}

function doTeam(state, ops, tokens) {
  if (tokens.length !== 4) {
    fail("ARG");
    return;
  }
  const teamId = parseUint(tokens[1], 999);
  const market = parseUint(tokens[3], 5);
  if (teamId === null || market === null || market < 1 || !validName(tokens[2])) {
    fail("ARG");
    return;
  }
  if (!mutationAllowed(state, ops)) {
    return;
  }
  const error = createTeam(state, teamId, tokens[2], market);
  if (error !== null) {
    fail(error);
    return;
  }
  record(ops, ["TEAM", teamId, tokens[2], market]);
  const team = state.teams.get(teamId);
  console.log(`OK TEAM id=${teamId} name=${tokens[2]} market=${market} fanbase=${team.fanbase}`);
}

function doSign(state, ops, tokens) {
  if (tokens.length !== 7) {
    fail("ARG");
    return;
  }
  const pid = parseUint(tokens[1], 9999);
  const tid = parseUint(tokens[2], 999);
  const rating = parseUint(tokens[5], 100);
  const salary = parseUint(tokens[6], MAX_INT);
  if (pid === null || tid === null || rating === null || salary === null ||
      rating < 1 || !validName(tokens[3]) || !validRole(tokens[4])) {
    fail("ARG");
    return;
  }
  if (!mutationAllowed(state, ops)) {
    return;
  }
  const error = signPlayer(state, pid, tid, tokens[3], tokens[4], rating, salary);
  if (error !== null) {
    fail(error);
    return;
  }
  record(ops, ["SIGN", pid, tid, tokens[3], tokens[4], rating, salary]);
  console.log(`OK SIGN id=${pid} team=${tid} role=${tokens[4]} rating=${rating} ` +
    `salary=${salary} budget=${state.budget} wage_bill=${state.wageBill}`);
}

function doMatch(state, ops, tokens) {
  if (tokens.length !== 5) {
    fail("ARG");
    return;
  }
  const home = parseUint(tokens[1], 999);
  const away = parseUint(tokens[2], 999);
  const hg = parseUint(tokens[3], 99);
  const ag = parseUint(tokens[4], 99);
  if (home === null || away === null || hg === null || ag === null) {
    fail("ARG");
    return;
  }
  if (!mutationAllowed(state, ops)) {
    return;
  }
  const revenueBefore = state.revenue;
  const error = recordMatch(state, home, away, hg, ag);
  if (error !== null) {
    fail(error);
    return;
  }
  record(ops, ["MATCH", home, away, hg, ag]);
  const revenue = state.revenue - revenueBefore;
  console.log(`OK MATCH home=${home} away=${away} score=${hg}-${ag} ` +
    `revenue=${revenue} budget=${state.budget}`);
}

function doUpdate(state, ops, tokens) {
  if (tokens.length !== 4) {
    fail("ARG");
    return;
  }
  const pid = parseUint(tokens[1], 9999);
  const rating = parseUint(tokens[2], 100);
  const salary = parseUint(tokens[3], MAX_INT);
  if (pid === null || rating === null || salary === null || rating < 1) {
    fail("ARG");
    return;
  }
  if (!mutationAllowed(state, ops)) {
    return;
  }
  const error = updatePlayer(state, pid, rating, salary);
  if (error !== null) {
    fail(error);
    return;
  }
  record(ops, ["UPDATE", pid, rating, salary]);
  console.log(`OK UPDATE id=${pid} rating=${rating} salary=${salary} ` +
    `budget=${state.budget} wage_bill=${state.wageBill}`);
}

function doRelease(state, ops, tokens) {
  if (tokens.length !== 2) {
    fail("ARG");
    return;
  }
  const pid = parseUint(tokens[1], 9999);
  if (pid === null) {
    fail("ARG");
    return;
  }
  if (!mutationAllowed(state, ops)) {
    return;
  }
  const error = releasePlayer(state, pid);
  if (error !== null) {
    fail(error);
    return;
  }
  record(ops, ["RELEASE", pid]);
  console.log(`OK RELEASE id=${pid} budget=${state.budget} wage_bill=${state.wageBill}`);
}

function doUndo(state, ops, tokens) {
  if (tokens.length !== 2) {
    fail("ARG");
    return;
  }
  const count = parseUint(tokens[1], MAX_OPS);
  if (count === null || count < 1) {
    fail("ARG");
    return;
  }
  const error = undo(state, ops, count);
  if (error !== null) {
    fail(error);
    return;
  }
  console.log(`OK UNDO n=${count} remaining=${ops.length} budget=${state.budget}`);
}

function doQuery(state, ops, tokens) {
  if (!state.initialized) {
    fail("NO_INIT");
    return;
  }
  if (tokens.length < 2) {
    fail("ARG");
    return;
  }
  const kind = tokens[1];
  if (kind === "TEAM") {
    if (tokens.length !== 3) {
      fail("ARG");
      return;
    }
    const teamId = parseUint(tokens[2], 999);
    if (teamId === null) {
      fail("ARG");
      return;
    }
    const lines = queryTeam(state, teamId);
    if (lines === null) {
      fail("NOT_FOUND");
      return;
    }
    lines.forEach((line) => console.log(line));
    return;
  }
  if (kind === "PLAYERS") {
    if (tokens.length !== 4) {
      fail("ARG");
      return;
    }
    let teamId = null;
    if (tokens[2] !== "ALL") {
      teamId = parseUint(tokens[2], 999);
      if (teamId === null) {
        fail("ARG");
        return;
      }
      if (!state.teams.has(teamId)) {
        fail("NOT_FOUND");
        return;
      }
    }
    let role = null;
    if (tokens[3] !== "ALL") {
      if (!validRole(tokens[3])) {
        fail("ARG");
        return;
      }
      role = tokens[3];
    }
    queryPlayers(state, teamId, role).forEach((line) => console.log(line));
    return;
  }
  if (kind === "STANDINGS") {
    if (tokens.length !== 2) {
      fail("ARG");
      return;
    }
    queryStandings(state).forEach((line) => console.log(line));
    return;
  }
  if (kind === "TOP") {
    if (tokens.length !== 3) {
      fail("ARG");
      return;
    }
    const limit = parseUint(tokens[2], 1000);
    if (limit === null) {
      fail("ARG");
      return;
    }
    queryTop(state, limit).forEach((line) => console.log(line));
    return;
  }
  fail("ARG");
}

function doStats(state) {
  if (!state.initialized) {
    fail("NO_INIT");
    return;
  }
  buildStats(state).forEach((line) => console.log(line));
}

function execute(tokens, state, ops) {
  const command = tokens[0];
  if (command === "QUIT") {
    if (tokens.length !== 1) {
      fail("ARG");
      return false;
    }
    return true;
  }
  if (command === "INIT") {
    doInit(state, ops, tokens);
  } else if (command === "TEAM") {
    doTeam(state, ops, tokens);
  } else if (command === "SIGN") {
    doSign(state, ops, tokens);
  } else if (command === "MATCH") {
    doMatch(state, ops, tokens);
  } else if (command === "UPDATE") {
    doUpdate(state, ops, tokens);
  } else if (command === "RELEASE") {
    doRelease(state, ops, tokens);
  } else if (command === "UNDO") {
    doUndo(state, ops, tokens);
  } else if (command === "QUERY") {
    doQuery(state, ops, tokens);
  } else if (command === "STATS") {
    if (tokens.length !== 1) {
      fail("ARG");
    } else {
      doStats(state);
    }
  } else {
    fail("SYNTAX");
  }
  return false;
}

function main() {
  const source = fs.readFileSync(0, "utf8");
  const state = new State();
  const ops = [];
  for (const line of source.split(/\r?\n/)) {
    const tokens = tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (execute(tokens, state, ops)) {
      break;
    }
  }
}

main();

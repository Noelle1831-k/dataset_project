const { parseIntStrict } = require("./parser");
const store = require("./store");
const analytics = require("./analytics");

function reportFacility(state, fid) {
  const idx = store.findFacility(state, fid);
  if (idx < 0) {
    console.log("ERR NOTFOUND");
    return;
  }
  const f = state.facilities[idx];
  console.log(`FAC ${f.fid} ${f.kind} ${f.size} ${f.appeal} ${f.capacity} ${f.income} ${f.upkeep}`);
}

function reportGuest(state, gid) {
  const idx = store.findGuest(state, gid);
  if (idx < 0) {
    console.log("ERR NOTFOUND");
    return;
  }
  const g = state.guests[idx];
  const avg = analytics.average(g.happySum, g.stayed);
  console.log(`GUEST ${g.gid} ${g.party} ${g.pref} ${g.nights} ${g.stayed} ${g.active ? 1 : 0} ${g.spent} ${avg}`);
}

function reportStats(state) {
  const cap = store.totalCapacity(state);
  const appeal = store.totalAppeal(state);
  const act = store.activeGuests(state).length;
  const occupied = store.occupiedParty(state);
  const net = state.revenueTotal - state.upkeepTotal;
  const avg = analytics.average(state.happyTotal, state.stayedTotal);
  console.log(`STATS ${state.day} ${state.capital} ${state.facilities.length} ${cap} ${appeal} ${act} ${occupied} ${state.revenueTotal} ${state.upkeepTotal} ${net} ${avg}`);
}

function cmdReport(state, tokens) {
  if (tokens.length < 2) {
    console.log("ERR SYNTAX");
    return;
  }
  if (tokens[1] === "STATS") {
    if (tokens.length !== 2) {
      console.log("ERR SYNTAX");
    } else {
      reportStats(state);
    }
    return;
  }
  if (tokens.length !== 3) {
    console.log("ERR SYNTAX");
    return;
  }
  if (tokens[1] === "FAC") {
    const fid = parseIntStrict(tokens[2], 1, 9999);
    if (fid === null) {
      console.log("ERR ARG");
    } else {
      reportFacility(state, fid);
    }
  } else if (tokens[1] === "GUEST") {
    const gid = parseIntStrict(tokens[2], 1, 9999);
    if (gid === null) {
      console.log("ERR ARG");
    } else {
      reportGuest(state, gid);
    }
  } else {
    console.log("ERR SYNTAX");
  }
}

module.exports = { reportFacility, reportGuest, reportStats, cmdReport };

const { parseIntStrict, parseType, parsePref, arity } = require("./parser");
const store = require("./store");
const analytics = require("./analytics");
const history = require("./history");

function cmdBuild(state, tokens) {
  if (!arity(tokens, 4)) {
    console.log("ERR SYNTAX");
    return;
  }
  const fid = parseIntStrict(tokens[1], 1, 9999);
  const kind = parseType(tokens[2]);
  const size = parseIntStrict(tokens[3], 1, 9);
  if (fid === null || kind === null || size === null) {
    console.log("ERR ARG");
    return;
  }
  if (state.facilities.length >= 64) {
    console.log("ERR LIMIT");
    return;
  }
  if (store.findFacility(state, fid) >= 0) {
    console.log("ERR EXISTS");
    return;
  }
  const metrics = analytics.metrics(kind, size);
  if (state.capital < metrics.cost) {
    console.log("ERR FUNDS");
    return;
  }
  history.push(state);
  state.capital -= metrics.cost;
  state.facilities.push(store.createFacility(fid, kind, size, metrics.appeal, metrics.capacity, metrics.upkeep));
  console.log(`OK BUILD ${fid} ${metrics.cost} ${state.capital}`);
}

function cmdGuest(state, tokens) {
  if (!arity(tokens, 5)) {
    console.log("ERR SYNTAX");
    return;
  }
  const gid = parseIntStrict(tokens[1], 1, 9999);
  const nights = parseIntStrict(tokens[2], 1, 30);
  const party = parseIntStrict(tokens[3], 1, 20);
  const pref = parsePref(tokens[4]);
  if (gid === null || nights === null || party === null || pref === null) {
    console.log("ERR ARG");
    return;
  }
  if (state.guests.length >= 128) {
    console.log("ERR LIMIT");
    return;
  }
  if (store.findGuest(state, gid) >= 0) {
    console.log("ERR EXISTS");
    return;
  }
  const fee = party * 50;
  if (state.capital < fee) {
    console.log("ERR FUNDS");
    return;
  }
  history.push(state);
  state.capital -= fee;
  state.guests.push(store.createGuest(gid, party, pref, nights));
  console.log(`OK GUEST ${gid} ${fee} ${state.capital}`);
}

function cmdStep(state, tokens) {
  if (!arity(tokens, 2)) {
    console.log("ERR SYNTAX");
    return;
  }
  const days = parseIntStrict(tokens[1], 1, 30);
  if (days === null) {
    console.log("ERR ARG");
    return;
  }
  history.push(state);
  let revenue = 0;
  let upkeep = 0;
  for (let d = 0; d < days; d += 1) {
    state.day += 1;
    let dayRevenue = 0;
    const cap = store.totalCapacity(state);
    const appeal = store.totalAppeal(state);
    const occupied = store.occupiedParty(state);
    for (const guest of store.activeGuests(state)) {
      const sat = analytics.satisfaction(state, guest, cap, appeal, occupied);
      const spend = guest.party * (50 + Math.floor(sat / 2));
      analytics.distribute(state, guest, spend);
      guest.spent += spend;
      guest.happySum += sat;
      guest.stayed += 1;
      guest.nights -= 1;
      if (guest.nights <= 0) {
        guest.active = false;
      }
      state.revenueTotal += spend;
      state.happyTotal += sat;
      state.stayedTotal += 1;
      dayRevenue += spend;
    }
    const pay = store.totalUpkeep(state);
    state.upkeepTotal += pay;
    state.capital += dayRevenue - pay;
    revenue += dayRevenue;
    upkeep += pay;
  }
  const active = store.activeGuests(state).length;
  console.log(`OK STEP ${days} ${revenue} ${upkeep} ${revenue - upkeep} ${state.capital} ${active}`);
}

module.exports = { cmdBuild, cmdGuest, cmdStep };

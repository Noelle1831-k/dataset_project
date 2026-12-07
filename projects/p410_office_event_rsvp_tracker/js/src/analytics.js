"use strict";

const { exactArity, parseInteger } = require("./parser");
const store = require("./store");

function tally(event) {
  const counts = { YES: 0, NO: 0, MAYBE: 0, PENDING: 0 };
  let headcount = 0;
  let maxParty = 0;
  const guests = store.guestList(event);
  for (let i = 0; i < guests.length; i += 1) {
    const guest = guests[i];
    const status = guest.status;
    counts[status] += 1;
    if (status === "YES") {
      headcount += guest.party;
      if (guest.party > maxParty) {
        maxParty = guest.party;
      }
    }
  }
  return { counts, headcount, maxParty };
}

function safeRatio(numerator, denominator, scale) {
  if (denominator <= 0) {
    return 0;
  }
  return Math.floor((numerator * scale) / denominator);
}

function statsLine(event) {
  const totals = tally(event);
  const counts = totals.counts;
  const invited = event.guests.size;
  const fillBp = safeRatio(totals.headcount, event.capacity, 10000);
  const meanBp = safeRatio(totals.headcount, counts.YES, 100);
  let overbook = 0;
  if (totals.headcount > event.capacity) {
    overbook = 1;
  }
  return (
    "STATS " + event.id + " " + invited + " " + counts.YES + " " + counts.NO + " " +
    counts.MAYBE + " " + counts.PENDING + " " + totals.headcount + " " + fillBp + " " +
    meanBp + " " + totals.maxParty + " " + overbook
  );
}

function handleStats(state, parts) {
  if (!exactArity(parts, 2)) {
    return ["ERR ARITY"];
  }
  const event = store.findEvent(state, parts[1]);
  if (event === null) {
    return ["ERR NO_EVENT"];
  }
  return [statsLine(event)];
}

function compareWindow(left, right) {
  if (left.start !== right.start) {
    return left.start - right.start;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function handleCal(state, parts) {
  if (!exactArity(parts, 3)) {
    return ["ERR ARITY"];
  }
  const low = parseInteger(parts[1], 0, 1000000);
  const high = parseInteger(parts[2], 0, 1000000);
  if (low === null || high === null) {
    return ["ERR BAD_TIME"];
  }
  if (low > high) {
    return ["ERR BAD_RANGE"];
  }
  const picked = [];
  for (const event of state.events.values()) {
    if (event.start >= low && event.start <= high) {
      picked.push(event);
    }
  }
  picked.sort(compareWindow);
  const lines = ["CAL " + picked.length];
  for (let i = 0; i < picked.length; i += 1) {
    const event = picked[i];
    const totals = tally(event);
    lines.push(
      event.id + " " + event.start + " " + event.name + " " + event.capacity + " " +
      totals.counts.YES + " " + totals.headcount
    );
  }
  return lines;
}

module.exports = { tally, safeRatio, statsLine, handleStats, handleCal, compareWindow };

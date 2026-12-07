"use strict";

const { exactArity, parseInteger } = require("./parser");
const store = require("./store");
const { compareId } = require("./query");

function compareRank(left, right) {
  if (left.party !== right.party) {
    return right.party - left.party;
  }
  if (left.tier !== right.tier) {
    return left.tier - right.tier;
  }
  return compareId(left, right);
}

function rankScore(guest) {
  return guest.party * 100 + (4 - guest.tier) * 20;
}

function selectConfirmed(event) {
  const guests = store.guestList(event);
  const chosen = [];
  for (let i = 0; i < guests.length; i += 1) {
    if (guests[i].status === "YES") {
      chosen.push(guests[i]);
    }
  }
  chosen.sort(compareRank);
  return chosen;
}

function handleRank(state, parts) {
  if (!exactArity(parts, 3)) {
    return ["ERR ARITY"];
  }
  const eid = parts[1];
  const limit = parseInteger(parts[2], 1, 50);
  if (limit === null) {
    return ["ERR BAD_COUNT"];
  }
  const event = store.findEvent(state, eid);
  if (event === null) {
    return ["ERR NO_EVENT"];
  }
  const chosen = selectConfirmed(event);
  let taken = chosen.length;
  if (limit < taken) {
    taken = limit;
  }
  const lines = ["RANK " + eid + " " + chosen.length + " " + taken];
  let position = 0;
  while (position < taken) {
    const guest = chosen[position];
    position += 1;
    lines.push(
      position + " " + guest.id + " " + guest.party + " " + guest.tier + " " + rankScore(guest)
    );
  }
  return lines;
}

module.exports = { compareRank, rankScore, selectConfirmed, handleRank };

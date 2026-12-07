"use strict";

const parser = require("./parser");
const store = require("./store");
const ranking = require("./ranking");
const analytics = require("./analytics");

function formatRoom(room) {
  const count = room.links.length;
  const joined = count > 0 ? room.links.join(",") : "-";
  let line = "ROOM " + room.id + " depth=" + room.depth;
  line += " ehp=" + room.ehp + "/" + room.emax;
  line += " eatk=" + room.eatk;
  line += " gold=" + room.gold;
  line += " key=" + room.key;
  line += " hidden=" + room.hidden;
  line += " cleared=" + room.cleared;
  line += " links=" + count + ":" + joined;
  return line;
}

function stateLine(state) {
  const hero = state.hero;
  let line = "STATE hp=" + hero.hp + "/" + hero.maxhp;
  line += " atk=" + hero.atk;
  line += " def=" + hero.def;
  line += " gold=" + hero.gold;
  line += " keys=" + hero.keys;
  line += " potions=" + hero.potions;
  line += " room=" + hero.room;
  line += " alive=" + hero.alive;
  line += " undoable=" + state.history.length;
  return line;
}

function allLines(state) {
  const ids = store.allIds(state);
  const lines = ["OK QUERY ALL n=" + ids.length];
  for (let i = 0; i < ids.length; i += 1) {
    lines.push(formatRoom(store.lookup(state, ids[i])));
  }
  return lines.join("\n");
}

function runQuery(state, args) {
  if (state.hero === null) {
    return "ERR NO_INIT";
  }
  if (args.length === 0) {
    return stateLine(state);
  }
  const head = args[0].toUpperCase();
  if (head === "STATE" && args.length === 1) {
    return stateLine(state);
  }
  if (head === "ALL" && args.length === 1) {
    return allLines(state);
  }
  if (head === "STATS" && args.length === 1) {
    return analytics.statsLine(state);
  }
  if (head === "TOP") {
    if (args.length !== 2) {
      return "ERR BAD_CMD";
    }
    const limit = parser.inRange(args[1], 1, 1000);
    if (limit === null) {
      return "ERR BAD_ARG";
    }
    return ranking.topLine(state, limit);
  }
  if (args.length !== 1) {
    return "ERR BAD_CMD";
  }
  const rid = args[0];
  if (!parser.validId(rid)) {
    return "ERR BAD_ARG";
  }
  const room = store.lookup(state, rid);
  if (room === null) {
    return "ERR ROOM_NOT_FOUND";
  }
  return formatRoom(room);
}

module.exports = {
  formatRoom,
  stateLine,
  allLines,
  runQuery,
};

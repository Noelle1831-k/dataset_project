const parser = require("./parser");
const store = require("./store");

function render(rooms) {
  const lines = [];
  for (let i = 0; i < rooms.length; i += 1) {
    const room = rooms[i];
    lines.push("ROOM " + room.id + " " + room.depth + " " + room.threat + " " + room.reward + " " + store.STATUS_NAMES[room.status]);
  }
  lines.push("COUNT " + rooms.length);
  return lines;
}

function queryRooms(game, args) {
  if (!game.ready) {
    return ["ERR STATE"];
  }
  if (args.length === 0) {
    return ["ERR SYNTAX"];
  }
  const mode = args[0];
  let selected = [];
  if (mode === "ALL" && args.length === 1) {
    selected = game.rooms;
  } else if (mode === "STATUS" && args.length === 2) {
    const wanted = args[1].toLowerCase();
    if (wanted === "all") {
      selected = game.rooms;
    } else if (parser.validStatus(wanted)) {
      const status = store.STATUS_NAMES.indexOf(wanted);
      selected = game.rooms.filter((room) => room.status === status);
    } else {
      return ["ERR DOMAIN"];
    }
  } else if (mode === "DEPTH" && args.length === 3) {
    const low = parser.parseInteger(args[1]);
    const high = parser.parseInteger(args[2]);
    if (low === null || high === null) {
      return ["ERR SYNTAX"];
    }
    if (low < 1 || high > 100 || low > high) {
      return ["ERR DOMAIN"];
    }
    selected = game.rooms.filter((room) => low <= room.depth && room.depth <= high);
  } else if (mode === "PREFIX" && args.length === 2) {
    if (!parser.isIdentifier(args[1])) {
      return ["ERR SYNTAX"];
    }
    selected = game.rooms.filter((room) => room.id.startsWith(args[1]));
  } else {
    return ["ERR SYNTAX"];
  }
  return render(selected);
}

module.exports = { queryRooms };

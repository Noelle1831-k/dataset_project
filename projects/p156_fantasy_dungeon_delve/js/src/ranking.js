const store = require("./store");

function efficiency(room) {
  return Math.floor((room.reward * 10000) / room.threat);
}

function rankRooms(game, limit) {
  if (!game.ready) {
    return ["ERR STATE"];
  }
  if (limit < 1 || limit > 1000) {
    return ["ERR DOMAIN"];
  }
  const candidates = game.rooms.filter((room) => room.status === store.STATUS_CLEARED);
  candidates.sort((left, right) => {
    const leftEff = efficiency(left);
    const rightEff = efficiency(right);
    if (leftEff !== rightEff) {
      return rightEff - leftEff;
    }
    if (left.reward !== right.reward) {
      return right.reward - left.reward;
    }
    if (left.threat !== right.threat) {
      return left.threat - right.threat;
    }
    if (left.id < right.id) {
      return -1;
    }
    return left.id > right.id ? 1 : 0;
  });
  const picked = candidates.slice(0, limit);
  const lines = [];
  for (let i = 0; i < picked.length; i += 1) {
    const room = picked[i];
    lines.push("RANK " + (i + 1) + " " + room.id + " " + efficiency(room) + " " + room.reward + " " + room.threat);
  }
  lines.push("COUNT " + picked.length);
  return lines;
}

module.exports = { rankRooms };

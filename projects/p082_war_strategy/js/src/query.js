const { error } = require("./parser");
const { validTid } = require("./store");

function stateText(game, tid) {
  if (!validTid(game, tid)) {
    return error("BAD_TERRITORY");
  }
  const territory = game.terr[tid - 1];
  const parts = ["STATE", tid, territory.owner, territory.garrison, territory.level, territory.value];
  return parts.join(" ");
}

function ownerLines(game, owner) {
  if (owner !== 0 && owner !== 1) {
    return [error("BAD_OWNER")];
  }
  const lines = [];
  for (let index = 1; index <= game.n; index += 1) {
    const territory = game.terr[index - 1];
    if (territory.owner !== owner) {
      continue;
    }
    const parts = ["T", index, territory.owner, territory.garrison, territory.level, territory.value];
    lines.push(parts.join(" "));
  }
  lines.push("COUNT " + lines.length);
  return lines;
}

module.exports = { stateText, ownerLines };

const st = require("./store");

function livingInDuel(store, duel) {
  const found = [];
  const ids = Object.keys(store.ninjas);
  for (let i = 0; i < ids.length; i += 1) {
    const ninja = store.ninjas[ids[i]];
    if (ninja.duel === duel && ninja.hp > 0) {
      found.push(ninja);
    }
  }
  return found;
}

function handleState(store, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const ninja = st.findNinja(store, args[0]);
  if (ninja === null) {
    return "ERR NO_NINJA";
  }
  const line = "STATE " + ninja.nid + " d" + ninja.duel + " " + ninja.hp + " " +
    ninja.stamina + " " + ninja.atk + " " + ninja.stance + " " +
    ninja.x + " " + ninja.y + " " + ninja.seq;
  return line;
}

module.exports = { livingInDuel, handleState };

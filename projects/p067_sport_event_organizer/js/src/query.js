function status(event) {
  if (event.played) {
    return "PLAYED";
  }
  if (event.totalPlayers >= event.capacity) {
    return "FULL";
  }
  return "OPEN";
}

function filterEvents(state, mode, argument) {
  const selected = [];
  for (let index = 0; index < state.events.length; index += 1) {
    const event = state.events[index];
    let keep = mode === "ALL";
    if (mode === "SPORT") {
      keep = event.sport === argument;
    } else if (mode === "DATE") {
      keep = event.date === argument;
    } else if (mode === "LOC") {
      keep = event.location === argument;
    }
    if (keep) {
      selected.push(index);
    }
  }
  return selected;
}

function printEvent(event) {
  const referee = event.referee === "" ? "-" : event.referee;
  console.log(
    "EVENT",
    event.id,
    event.sport,
    event.date,
    event.location,
    event.capacity,
    event.teamIds.length,
    referee,
    status(event),
    String(event.homeScore) + "-" + String(event.awayScore)
  );
}

function printEvents(state, indices) {
  for (const index of indices) {
    printEvent(state.events[index]);
  }
}

module.exports = { status, filterEvents, printEvent, printEvents };

function compareCars(a, b) {
  if (a.finished !== b.finished) {
    return b.finished - a.finished;
  }
  if (a.finished) {
    if (a.elapsed !== b.elapsed) {
      return a.elapsed - b.elapsed;
    }
    if (a.points !== b.points) {
      return b.points - a.points;
    }
  } else {
    if (a.pos !== b.pos) {
      return b.pos - a.pos;
    }
    if (a.points !== b.points) {
      return b.points - a.points;
    }
  }
  if (a.cid < b.cid) {
    return -1;
  }
  if (a.cid > b.cid) {
    return 1;
  }
  return 0;
}

function orderedCars(state) {
  return state.cars.slice().sort(compareCars);
}

function placeLine(place, car) {
  const status = car.finished ? "FIN" : "RUN";
  return `${place} ${car.cid} ${status} ${car.pos} ${car.points} ${car.elapsed}`;
}

function cmdRank(state, args) {
  if (args.length > 0) {
    return "ERR BAD_ARGS";
  }
  const ordered = orderedCars(state);
  const lines = [`RANK ${ordered.length}`];
  for (let place = 0; place < ordered.length; place += 1) {
    lines.push(placeLine(place + 1, ordered[place]));
  }
  return lines;
}

module.exports = { compareCars, orderedCars, placeLine, cmdRank };

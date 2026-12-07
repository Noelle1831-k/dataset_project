const { Track } = require("./store");
const { inScale, modeName, rootName } = require("./parser");

function intervalFor(mode, style) {
  if (style === 0) {
    return mode === 0 ? 4 : 3;
  }
  if (style === 1) {
    return 7;
  }
  if (style === 2) {
    return mode === 0 ? 9 : 8;
  }
  return 12;
}

function longestRun(notes) {
  if (notes.length === 0) {
    return 0;
  }
  let best = 1;
  let current = 1;
  for (let index = 1; index < notes.length; index += 1) {
    if (notes[index].pitch >= notes[index - 1].pitch) {
      current += 1;
    } else {
      current = 1;
    }
    if (current > best) {
      best = current;
    }
  }
  return best;
}

function addTrack(store, trackId, root, mode, tempo, level) {
  if (tempo < 30 || tempo > 240) {
    return "ERR TEMPO";
  }
  if (level < 0 || level > 100) {
    return "ERR LEVEL";
  }
  if (store.find(trackId) !== undefined) {
    return "ERR EXISTS";
  }
  store.append(new Track(trackId, root, mode, tempo, level));
  return null;
}

function addNote(store, trackId, pitch, duration) {
  const track = store.find(trackId);
  if (track === undefined) {
    return "ERR NOT_FOUND";
  }
  if (track.notes.length >= 128) {
    return "ERR CAPACITY";
  }
  track.notes.push({ pitch: pitch, duration: duration, src: track.notes.length });
  return null;
}

function updateTrack(store, trackId, field, value) {
  const track = store.find(trackId);
  if (track === undefined) {
    return "ERR NOT_FOUND";
  }
  if (field === 0) {
    if (value < 30 || value > 240) {
      return "ERR TEMPO";
    }
    track.tempo = value;
  } else if (field === 1) {
    if (value < 0 || value > 100) {
      return "ERR LEVEL";
    }
    track.level = value;
    track.clearHarmony();
  } else if (field === 2) {
    if (value < 0 || value > 11) {
      return "ERR ROOT";
    }
    track.root = value;
    track.clearHarmony();
  } else {
    if (value !== 0 && value !== 1) {
      return "ERR MODE";
    }
    track.mode = value;
    track.clearHarmony();
  }
  return null;
}

function deleteTrack(store, trackId) {
  const track = store.find(trackId);
  if (track === undefined) {
    return "ERR NOT_FOUND";
  }
  store.remove(track);
  return null;
}

function harmonizeTrack(store, trackId, style) {
  const track = store.find(trackId);
  if (track === undefined) {
    return { err: "ERR NOT_FOUND" };
  }
  const noteCount = track.notes.length;
  if (noteCount === 0) {
    return { err: "ERR EMPTY_TRACK" };
  }
  const amount = Math.floor((noteCount * track.level + 99) / 100);
  const interval = intervalFor(track.mode, style);
  const harmony = [];
  for (let index = 0; index < amount; index += 1) {
    const source = track.notes[index];
    let pitch = source.pitch + interval;
    while (pitch > 127) {
      pitch -= 12;
    }
    let guard = 0;
    while (!inScale(pitch, track.root, track.mode) && guard < 6) {
      pitch += 1;
      if (pitch > 127) {
        pitch -= 12;
      }
      guard += 1;
    }
    harmony.push({ pitch: pitch, duration: source.duration, src: index });
  }
  track.harmony = harmony;
  const coverage = Math.floor((amount * 100) / noteCount);
  const distinct = new Set(harmony.map((event) => event.pitch)).size;
  const run = longestRun(track.notes);
  let score = coverage * 6 + track.level * 3 + run * 8 + distinct * 2;
  if (score > 1000) {
    score = 1000;
  }
  track.score = score;
  return {
    err: null,
    count: amount,
    coverage: coverage,
    score: score,
    style: style,
  };
}

function normalizedSet(field, value) {
  if (field === 2) {
    return rootName(value);
  }
  if (field === 3) {
    return modeName(value);
  }
  return String(value);
}

module.exports = {
  intervalFor,
  longestRun,
  addTrack,
  addNote,
  updateTrack,
  deleteTrack,
  harmonizeTrack,
  normalizedSet,
};

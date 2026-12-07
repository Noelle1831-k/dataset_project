function cloneEvent(event) {
  return { pitch: event.pitch, duration: event.duration, src: event.src };
}

class Track {
  constructor(trackId, root, mode, tempo, level) {
    this.id = trackId;
    this.root = root;
    this.mode = mode;
    this.tempo = tempo;
    this.level = level;
    this.notes = [];
    this.harmony = [];
    this.score = 0;
  }

  noteCount() {
    return this.notes.length;
  }

  harmonyCount() {
    return this.harmony.length;
  }

  clearHarmony() {
    this.harmony = [];
    this.score = 0;
  }

  clone() {
    const copy = new Track(this.id, this.root, this.mode, this.tempo, this.level);
    for (let index = 0; index < this.notes.length; index += 1) {
      copy.notes.push(cloneEvent(this.notes[index]));
    }
    for (let index = 0; index < this.harmony.length; index += 1) {
      copy.harmony.push(cloneEvent(this.harmony[index]));
    }
    copy.score = this.score;
    return copy;
  }

  noteSummary() {
    if (this.notes.length === 0) {
      return "NONE";
    }
    return this.notes.map((event) => event.pitch + "/" + event.duration).join(",");
  }

  harmonySummary() {
    if (this.harmony.length === 0) {
      return "NONE";
    }
    return this.harmony.map((event) => event.pitch + "/" + event.duration).join(",");
  }
}

class Store {
  constructor() {
    this.tracks = [];
  }

  count() {
    return this.tracks.length;
  }

  find(trackId) {
    for (let index = 0; index < this.tracks.length; index += 1) {
      if (this.tracks[index].id === trackId) {
        return this.tracks[index];
      }
    }
    return undefined;
  }

  append(track) {
    this.tracks.push(track);
  }

  remove(track) {
    for (let index = 0; index < this.tracks.length; index += 1) {
      if (this.tracks[index] === track) {
        this.tracks.splice(index, 1);
        return true;
      }
    }
    return false;
  }

  clone() {
    const copy = new Store();
    for (let index = 0; index < this.tracks.length; index += 1) {
      copy.tracks.push(this.tracks[index].clone());
    }
    return copy;
  }

  restore(snapshot) {
    this.tracks = snapshot.clone().tracks;
  }

  totalNotes() {
    let total = 0;
    for (let index = 0; index < this.tracks.length; index += 1) {
      total += this.tracks[index].notes.length;
    }
    return total;
  }

  totalHarmony() {
    let total = 0;
    for (let index = 0; index < this.tracks.length; index += 1) {
      total += this.tracks[index].harmony.length;
    }
    return total;
  }
}

module.exports = { Track, Store, cloneEvent };

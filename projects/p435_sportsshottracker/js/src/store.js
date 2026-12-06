class Store {
  constructor() {
    this.shots = new Map();
    this.nextSeq = 1;
  }

  find(ident) {
    const shot = this.shots.get(ident);
    return shot === undefined ? null : shot;
  }

  insert(shot) {
    if (this.shots.has(shot.id)) {
      return false;
    }
    this.shots.set(shot.id, shot);
    return true;
  }

  remove(ident) {
    const shot = this.find(ident);
    if (shot === null) {
      return null;
    }
    this.shots.delete(ident);
    return shot;
  }

  restore(shot) {
    this.shots.set(shot.id, { ...shot });
  }

  active() {
    return Array.from(this.shots.values());
  }

  nextSequence() {
    const value = this.nextSeq;
    this.nextSeq += 1;
    return value;
  }

  count() {
    return this.shots.size;
  }
}

function makeShot(values, sequence) {
  return { ...values, seq: sequence };
}

function pointsForType(type) {
  if (type === 1) {
    return 3;
  }
  if (type === 2) {
    return 1;
  }
  return 2;
}

function zoneName(distance) {
  if (distance <= 3) {
    return "PAINT";
  }
  if (distance <= 15) {
    return "MID";
  }
  if (distance <= 23) {
    return "LONG";
  }
  return "DEEP";
}

module.exports = { Store, makeShot, pointsForType, zoneName };

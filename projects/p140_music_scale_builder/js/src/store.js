const MAX_SCALES = 64;
const MAX_DEGREES = 12;
const MAX_HISTORY = 16;

function compareNumbers(left, right) {
  return left - right;
}

class Scale {
  constructor(id, root, lo, hi) {
    this.id = id;
    this.root = root;
    this.lo = lo;
    this.hi = hi;
    this.degrees = [];
  }

  count() {
    return this.degrees.length;
  }

  addDegree(semitone) {
    this.degrees.push(semitone);
    this.degrees.sort(compareNumbers);
  }

  removeDegree(index) {
    this.degrees.splice(index, 1);
  }

  replaceDegree(index, semitone) {
    this.degrees[index] = semitone;
    this.degrees.sort(compareNumbers);
  }

  span() {
    if (this.degrees.length === 0) {
      return 0;
    }
    const last = this.degrees[this.degrees.length - 1];
    return 12 * (this.hi - this.lo) + last - this.degrees[0];
  }

  copy() {
    const other = new Scale(this.id, this.root, this.lo, this.hi);
    other.degrees = this.degrees.slice();
    return other;
  }
}

class State {
  constructor() {
    this.scales = [];
  }

  find(id) {
    for (let index = 0; index < this.scales.length; index += 1) {
      if (this.scales[index].id === id) {
        return this.scales[index];
      }
    }
    return null;
  }

  occupied() {
    return this.scales.length;
  }

  isFull() {
    return this.scales.length >= MAX_SCALES;
  }

  insert(scale) {
    this.scales.push(scale);
    this.scales.sort((left, right) => (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
  }

  snapshot() {
    return this.scales.map((scale) => scale.copy());
  }

  restore(snapshot) {
    this.scales = snapshot.map((scale) => scale.copy());
  }
}

module.exports = { Scale, State, MAX_SCALES, MAX_DEGREES, MAX_HISTORY };

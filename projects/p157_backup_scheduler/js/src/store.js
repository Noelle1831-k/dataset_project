class Job {
  constructor(id, name, dest, freq, priority, size) {
    this.id = id;
    this.name = name;
    this.dest = dest;
    this.freq = freq;
    this.priority = priority;
    this.size = size;
    this.enabled = 1;
    this.lastDay = -1;
  }

  copy() {
    const other = new Job(this.id, this.name, this.dest, this.freq,
      this.priority, this.size);
    other.enabled = this.enabled;
    other.lastDay = this.lastDay;
    return other;
  }
}

class Store {
  constructor() {
    this.jobs = new Map();
  }

  clone() {
    const result = new Store();
    for (const [id, job] of this.jobs) {
      result.jobs.set(id, job.copy());
    }
    return result;
  }

  find(id) {
    return this.jobs.get(id);
  }

  ordered() {
    const ids = Array.from(this.jobs.keys()).sort((a, b) => a - b);
    return ids.map((id) => this.jobs.get(id));
  }

  count() {
    return this.jobs.size;
  }

  remove(id) {
    return this.jobs.delete(id);
  }
}

module.exports = { Job, Store };

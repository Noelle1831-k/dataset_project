"use strict";

class Track {
    constructor(tid, base) {
        this.tid = tid;
        this.base = base;
        this.samples = [];
    }

    last_ms() {
        if (this.samples.length === 0) {
            return -1;
        }
        return this.samples[this.samples.length - 1].ms;
    }

    index_of(ms) {
        let low = 0;
        let high = this.samples.length - 1;
        while (low <= high) {
            const mid = low + Math.floor((high - low) / 2);
            if (this.samples[mid].ms === ms) {
                return mid;
            }
            if (this.samples[mid].ms < ms) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        return -1;
    }

    add_sample(ms, bpm) {
        this.samples.push({ ms, bpm });
        return true;
    }

    insert_sample(ms, bpm) {
        let pos = 0;
        while (pos < this.samples.length && this.samples[pos].ms < ms) {
            pos += 1;
        }
        if (pos < this.samples.length && this.samples[pos].ms === ms) {
            return false;
        }
        this.samples.splice(pos, 0, { ms, bpm });
        return true;
    }

    set_sample(ms, bpm) {
        const pos = this.index_of(ms);
        if (pos < 0) {
            return false;
        }
        this.samples[pos] = { ms, bpm };
        return true;
    }

    del_sample(ms) {
        const pos = this.index_of(ms);
        if (pos < 0) {
            return false;
        }
        this.samples.splice(pos, 1);
        return true;
    }

    bpm_values() {
        return this.samples.map((pair) => pair.bpm);
    }
}

class Store {
    constructor() {
        this.tracks = new Map();
    }

    exists(tid) {
        return this.tracks.has(tid);
    }

    get(tid) {
        if (!this.tracks.has(tid)) {
            return null;
        }
        return this.tracks.get(tid);
    }

    create(tid, base) {
        if (this.tracks.has(tid)) {
            return false;
        }
        this.tracks.set(tid, new Track(tid, base));
        return true;
    }

    drop(tid) {
        if (!this.tracks.has(tid)) {
            return null;
        }
        const track = this.tracks.get(tid);
        this.tracks.delete(tid);
        return track;
    }

    restore(track) {
        this.tracks.set(track.tid, track);
        return true;
    }

    ids() {
        return Array.from(this.tracks.keys());
    }

    size() {
        return this.tracks.size;
    }
}

module.exports = { Track, Store };

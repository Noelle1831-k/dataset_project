"use strict";

const MAX_STOPS = 256;

class Stop {
    constructor(sid, pos, r, g, b, a) {
        this.sid = sid;
        this.pos = pos;
        this.r = r;
        this.g = g;
        this.b = b;
        this.a = a;
    }

    copy() {
        return new Stop(this.sid, this.pos, this.r, this.g, this.b, this.a);
    }

    field(name) {
        if (name === "p") {
            return this.pos;
        }
        if (name === "r") {
            return this.r;
        }
        if (name === "g") {
            return this.g;
        }
        if (name === "b") {
            return this.b;
        }
        return this.a;
    }

    setField(name, value) {
        if (name === "p") {
            this.pos = value;
        } else if (name === "r") {
            this.r = value;
        } else if (name === "g") {
            this.g = value;
        } else if (name === "b") {
            this.b = value;
        } else {
            this.a = value;
        }
    }
}

class Store {
    constructor() {
        this.items = [];
    }

    clone() {
        return this.items.map((item) => item.copy());
    }

    restore(snapshot) {
        this.items = snapshot.map((item) => item.copy());
    }

    find(sid) {
        for (let index = 0; index < this.items.length; index += 1) {
            if (this.items[index].sid === sid) {
                return index;
            }
        }
        return -1;
    }

    add(stop) {
        if (this.items.length >= MAX_STOPS || this.find(stop.sid) >= 0) {
            return false;
        }
        this.items.push(stop);
        return true;
    }

    remove(sid) {
        const index = this.find(sid);
        if (index < 0) {
            return false;
        }
        this.items.splice(index, 1);
        return true;
    }

    ordered() {
        return this.items.slice().sort((left, right) => {
            if (left.pos !== right.pos) {
                return left.pos - right.pos;
            }
            return left.sid < right.sid ? -1 : left.sid > right.sid ? 1 : 0;
        });
    }
}

module.exports = { Store, Stop, MAX_STOPS };

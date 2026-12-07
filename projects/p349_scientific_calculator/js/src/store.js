const MAX_VARS = 256;

class Store {
    constructor() {
        this.variables = new Map();
    }

    size() {
        return this.variables.size;
    }

    contains(name) {
        return this.variables.has(name);
    }

    get(name) {
        return this.variables.get(name);
    }

    set(name, value) {
        if (!this.variables.has(name) && this.variables.size >= MAX_VARS) {
            return false;
        }
        this.variables.set(name, value);
        return true;
    }

    delete(name) {
        if (!this.variables.has(name)) {
            return false;
        }
        this.variables.delete(name);
        return true;
    }

    names() {
        const ordered = [];
        for (const name of this.variables.keys()) {
            ordered.push(name);
        }
        ordered.sort((a, b) => (a < b ? -1 : a > b ? 1 : 0));
        return ordered;
    }

    values() {
        const ordered = [];
        for (const name of this.names()) {
            ordered.push([name, this.variables.get(name)]);
        }
        return ordered;
    }

    total() {
        let result = 0;
        for (const value of this.variables.values()) {
            result += value;
        }
        return result;
    }

    minimum() {
        let result = 0;
        for (const value of this.variables.values()) {
            result = value;
            break;
        }
        for (const value of this.variables.values()) {
            if (value < result) {
                result = value;
            }
        }
        return result;
    }

    maximum() {
        let result = 0;
        for (const value of this.variables.values()) {
            result = value;
            break;
        }
        for (const value of this.variables.values()) {
            if (value > result) {
                result = value;
            }
        }
        return result;
    }
}

module.exports = { MAX_VARS, Store };

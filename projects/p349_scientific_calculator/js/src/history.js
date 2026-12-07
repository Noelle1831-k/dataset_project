const MAX_HISTORY = 1024;
const MAX_VARS = 256;

class History {
    constructor() {
        this.entries = [];
    }

    recordSet(store, name) {
        this.entries.push({
            kind: "set",
            name,
            oldExists: store.contains(name),
            oldValue: store.get(name),
        });
    }

    recordDelete(store, name) {
        this.entries.push({
            kind: "delete",
            name,
            oldExists: true,
            oldValue: store.get(name),
        });
    }

    depth() {
        return this.entries.length;
    }

    popAction() {
        return this.entries.pop();
    }

    undo(store) {
        if (this.entries.length === 0) {
            return false;
        }
        const action = this.popAction();
        if (action.oldExists) {
            if (!store.contains(action.name) && store.size() >= MAX_VARS) {
                return false;
            }
            store.set(action.name, action.oldValue);
        } else {
            store.delete(action.name);
        }
        return true;
    }
}

module.exports = { MAX_HISTORY, MAX_VARS, History };

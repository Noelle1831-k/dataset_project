const { lexError } = require("./lexer");

function createJournal() {
    const states = [{}];
    let version = 0;

    function commit(state) {
        version += 1;
        states.length = version;
        states.push(state);
    }

    function rollback(target) {
        if (target < 0 || target > version || target >= states.length) {
            throw lexError("NO_REV");
        }
        const state = states[target];
        states.length = target + 1;
        version = target;
        return state;
    }

    function revisions() {
        return version + 1;
    }

    function latest() {
        return states[version];
    }

    function getVersion() {
        return version;
    }

    return { commit, rollback, revisions, latest, getVersion };
}

module.exports = { createJournal };

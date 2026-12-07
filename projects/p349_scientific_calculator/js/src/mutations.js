const parser = require("./parser");

const MAX_VARS = 256;

function cmdSet(store, history, name, expression) {
    if (!store.contains(name) && store.size() >= MAX_VARS) {
        return "ERR CAPACITY";
    }
    const result = parser.evaluateExpression(expression, store.variables);
    if (result.err !== null) {
        return "ERR " + result.err;
    }
    history.recordSet(store, name);
    store.set(name, result.value);
    return "OK " + name + " " + result.value;
}

function cmdDelete(store, history, name) {
    if (!store.contains(name)) {
        return "ERR UNKNOWN";
    }
    history.recordDelete(store, name);
    store.delete(name);
    return "OK " + name;
}

function cmdEval(store, expression) {
    const result = parser.evaluateExpression(expression, store.variables);
    if (result.err !== null) {
        return "ERR " + result.err;
    }
    return "RESULT " + result.value;
}

function applyMutation(store, history, name, expression) {
    return cmdSet(store, history, name, expression);
}

function destructiveDelete(store, history, name) {
    return cmdDelete(store, history, name);
}

module.exports = { MAX_VARS, cmdSet, cmdDelete, cmdEval, applyMutation, destructiveDelete };

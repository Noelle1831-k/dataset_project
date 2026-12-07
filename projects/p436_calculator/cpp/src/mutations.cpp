#include "app.hpp"

using namespace std;

struct UnitDef {
    const char *code;
    const char *dim;
    long long factor;
};

static const UnitDef UNIT_TABLE[] = {
    {"mm", "LEN", 1}, {"cm", "LEN", 10}, {"m", "LEN", 1000},
    {"km", "LEN", 1000000}, {"in", "LEN", 254}, {"ft", "LEN", 3048},
    {"mg", "MAS", 1}, {"g", "MAS", 1000}, {"kg", "MAS", 1000000},
    {"lb", "MAS", 453592}, {"oz", "MAS", 28350},
    {"ms", "TIM", 1}, {"s", "TIM", 1000}, {"min", "TIM", 60000},
    {"h", "TIM", 3600000},
};

static bool unit_lookup(const string &code, string &dim, long long &factor) {
    int total = (int)(sizeof(UNIT_TABLE) / sizeof(UNIT_TABLE[0]));
    for (int i = 0; i < total; i += 1) {
        if (code == UNIT_TABLE[i].code) {
            dim = UNIT_TABLE[i].dim;
            factor = UNIT_TABLE[i].factor;
            return true;
        }
    }
    return false;
}

vector<string> cmd_set(Store &store, History &hist, const vector<string> &args) {
    vector<string> out;
    if (args.size() != 2) {
        out.push_back("ERR ARG SET");
        return out;
    }
    string name = args[0];
    if (!is_name(name)) {
        out.push_back("ERR NAME " + name);
        return out;
    }
    long long value = 0;
    if (!parse_integer(args[1], value)) {
        out.push_back("ERR NUM " + args[1]);
        return out;
    }
    long long prev = 0;
    bool existed = store.get(name, prev);
    hist.record("SET", name, existed, prev);
    store.put(name, value);
    hist.annotate("SET " + name + " " + to_string(value));
    out.push_back("OK SET " + name + " " + to_string(value));
    return out;
}

vector<string> cmd_del(Store &store, History &hist, const vector<string> &args) {
    vector<string> out;
    if (args.size() != 1) {
        out.push_back("ERR ARG DEL");
        return out;
    }
    string name = args[0];
    if (!is_name(name)) {
        out.push_back("ERR NAME " + name);
        return out;
    }
    long long old = 0;
    if (!store.get(name, old)) {
        out.push_back("ERR NOENT " + name);
        return out;
    }
    hist.record("DEL", name, true, old);
    hist.annotate("DEL " + name + " " + to_string(old));
    store.remove(name);
    out.push_back("OK DEL " + name);
    return out;
}

long long apply_op(const string &op, long long a, long long b, string &err) {
    err = "";
    long long value = 0;
    if (op == "ADD") {
        value = a + b;
    } else if (op == "SUB") {
        value = a - b;
    } else if (op == "MUL") {
        value = a * b;
    } else if (op == "DIV") {
        if (b == 0) {
            err = "DIVZERO";
            return 0;
        }
        return trunc_div(a, b);
    } else if (op == "MOD") {
        if (b == 0) {
            err = "DIVZERO";
            return 0;
        }
        return a - trunc_div(a, b) * b;
    } else if (op == "POW") {
        if (b < 0 || b > MAX_POW) {
            err = "RANGE";
            return 0;
        }
        value = 1;
        long long step = 0;
        while (step < b) {
            value *= a;
            if (value > LIMIT || value < -LIMIT) {
                err = "RANGE";
                return 0;
            }
            step += 1;
        }
    } else if (op == "PCT") {
        value = trunc_div(a * b, 100);
    } else {
        err = "BADARG";
        return 0;
    }
    if (value > LIMIT || value < -LIMIT) {
        err = "RANGE";
        return 0;
    }
    return value;
}

vector<string> cmd_calc(Store &store, History &hist, const vector<string> &args) {
    vector<string> out;
    if (args.size() != 4) {
        out.push_back("ERR ARG CALC");
        return out;
    }
    string name = args[0];
    string op = op_code(args[1]);
    if (!is_name(name)) {
        out.push_back("ERR NAME " + name);
        return out;
    }
    if (op.empty()) {
        out.push_back("ERR BADARG " + args[1]);
        return out;
    }
    long long a = 0;
    long long b = 0;
    string status = "";
    if (!resolve_operand(store, args[2], a, status)) {
        out.push_back("ERR " + status + " " + args[2]);
        return out;
    }
    if (!resolve_operand(store, args[3], b, status)) {
        out.push_back("ERR " + status + " " + args[3]);
        return out;
    }
    string err = "";
    long long value = apply_op(op, a, b, err);
    if (!err.empty()) {
        out.push_back("ERR " + err);
        return out;
    }
    long long prev = 0;
    bool existed = store.get(name, prev);
    hist.record("CALC", name, existed, prev);
    hist.annotate("CALC " + name + " " + op + " " + args[2] + " " + args[3] + " " + to_string(value));
    store.put(name, value);
    out.push_back("OK CALC " + name + " " + to_string(value));
    return out;
}

vector<string> cmd_conv(Store &store, History &hist, const vector<string> &args) {
    vector<string> out;
    if (args.size() != 4) {
        out.push_back("ERR ARG CONV");
        return out;
    }
    string name = args[0];
    string src = args[1];
    string dst = args[2];
    if (!is_name(name)) {
        out.push_back("ERR NAME " + name);
        return out;
    }
    string src_dim = "";
    string dst_dim = "";
    long long src_factor = 1;
    long long dst_factor = 1;
    if (!unit_lookup(src, src_dim, src_factor)) {
        out.push_back("ERR UNIT " + src);
        return out;
    }
    if (!unit_lookup(dst, dst_dim, dst_factor)) {
        out.push_back("ERR UNIT " + dst);
        return out;
    }
    if (src_dim != dst_dim) {
        out.push_back("ERR DIM " + src + " " + dst);
        return out;
    }
    long long value = 0;
    if (!parse_integer(args[3], value)) {
        out.push_back("ERR NUM " + args[3]);
        return out;
    }
    long long result = trunc_div(value * src_factor, dst_factor);
    if (result > LIMIT || result < -LIMIT) {
        out.push_back("ERR RANGE");
        return out;
    }
    long long prev = 0;
    bool existed = store.get(name, prev);
    hist.record("CONV", name, existed, prev);
    hist.annotate("CONV " + name + " " + src + " " + dst + " " + to_string(value) + " " + to_string(result));
    store.put(name, result);
    out.push_back("OK CONV " + name + " " + to_string(result));
    return out;
}

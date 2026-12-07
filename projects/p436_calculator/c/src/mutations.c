#include "app.h"

typedef struct {
    const char *code;
    const char *dim;
    long long factor;
} UnitDef;

static const UnitDef UNIT_TABLE[UNIT_TOTAL] = {
    {"mm", "LEN", 1}, {"cm", "LEN", 10}, {"m", "LEN", 1000},
    {"km", "LEN", 1000000}, {"in", "LEN", 254}, {"ft", "LEN", 3048},
    {"mg", "MAS", 1}, {"g", "MAS", 1000}, {"kg", "MAS", 1000000},
    {"lb", "MAS", 453592}, {"oz", "MAS", 28350},
    {"ms", "TIM", 1}, {"s", "TIM", 1000}, {"min", "TIM", 60000},
    {"h", "TIM", 3600000},
};

static bool unit_lookup(const char *code, const char **dim, long long *factor) {
    int i = 0;
    while (i < UNIT_TOTAL) {
        if (strcmp(code, UNIT_TABLE[i].code) == 0) {
            *dim = UNIT_TABLE[i].dim;
            *factor = UNIT_TABLE[i].factor;
            return true;
        }
        i += 1;
    }
    return false;
}

int cmd_set(Store *store, History *hist, char **args, int argc, Output *out) {
    int before = out->count;
    char line[OUT_LINE];
    if (argc != 2) {
        out_add(out, "ERR ARG SET");
        return out->count - before;
    }
    const char *name = args[0];
    if (!is_name(name)) {
        snprintf(line, sizeof(line), "ERR NAME %s", name);
        out_add(out, line);
        return out->count - before;
    }
    long long value = 0;
    if (!parse_integer(args[1], &value)) {
        snprintf(line, sizeof(line), "ERR NUM %s", args[1]);
        out_add(out, line);
        return out->count - before;
    }
    long long prev = 0;
    bool existed = store_get(store, name, &prev);
    hist_record(hist, "SET", name, existed, prev);
    store_put(store, name, value);
    snprintf(line, sizeof(line), "SET %s %lld", name, value);
    hist_annotate_text(hist, line);
    snprintf(line, sizeof(line), "OK SET %s %lld", name, value);
    out_add(out, line);
    return out->count - before;
}

int cmd_del(Store *store, History *hist, char **args, int argc, Output *out) {
    int before = out->count;
    char line[OUT_LINE];
    if (argc != 1) {
        out_add(out, "ERR ARG DEL");
        return out->count - before;
    }
    const char *name = args[0];
    if (!is_name(name)) {
        snprintf(line, sizeof(line), "ERR NAME %s", name);
        out_add(out, line);
        return out->count - before;
    }
    long long old = 0;
    if (!store_get(store, name, &old)) {
        snprintf(line, sizeof(line), "ERR NOENT %s", name);
        out_add(out, line);
        return out->count - before;
    }
    hist_record(hist, "DEL", name, true, old);
    snprintf(line, sizeof(line), "DEL %s %lld", name, old);
    hist_annotate_text(hist, line);
    store_remove(store, name);
    snprintf(line, sizeof(line), "OK DEL %s", name);
    out_add(out, line);
    return out->count - before;
}

long long apply_op(const char *op, long long a, long long b, const char **err) {
    *err = "";
    long long value = 0;
    if (strcmp(op, "ADD") == 0) {
        value = a + b;
    } else if (strcmp(op, "SUB") == 0) {
        value = a - b;
    } else if (strcmp(op, "MUL") == 0) {
        value = a * b;
    } else if (strcmp(op, "DIV") == 0) {
        if (b == 0) {
            *err = "DIVZERO";
            return 0;
        }
        return trunc_div(a, b);
    } else if (strcmp(op, "MOD") == 0) {
        if (b == 0) {
            *err = "DIVZERO";
            return 0;
        }
        return a - trunc_div(a, b) * b;
    } else if (strcmp(op, "POW") == 0) {
        if (b < 0 || b > MAX_POW) {
            *err = "RANGE";
            return 0;
        }
        value = 1;
        long long step = 0;
        while (step < b) {
            value *= a;
            if (value > VALUE_LIMIT || value < -VALUE_LIMIT) {
                *err = "RANGE";
                return 0;
            }
            step += 1;
        }
    } else if (strcmp(op, "PCT") == 0) {
        value = trunc_div(a * b, 100);
    } else {
        *err = "BADARG";
        return 0;
    }
    if (value > VALUE_LIMIT || value < -VALUE_LIMIT) {
        *err = "RANGE";
        return 0;
    }
    return value;
}

int cmd_calc(Store *store, History *hist, char **args, int argc, Output *out) {
    int before = out->count;
    char line[OUT_LINE];
    if (argc != 4) {
        out_add(out, "ERR ARG CALC");
        return out->count - before;
    }
    const char *name = args[0];
    const char *op = op_code(args[1]);
    if (!is_name(name)) {
        snprintf(line, sizeof(line), "ERR NAME %s", name);
        out_add(out, line);
        return out->count - before;
    }
    if (op[0] == '\0') {
        snprintf(line, sizeof(line), "ERR BADARG %s", args[1]);
        out_add(out, line);
        return out->count - before;
    }
    long long a = 0;
    long long b = 0;
    const char *status = "";
    if (!resolve_operand(store, args[2], &a, &status)) {
        snprintf(line, sizeof(line), "ERR %s %s", status, args[2]);
        out_add(out, line);
        return out->count - before;
    }
    if (!resolve_operand(store, args[3], &b, &status)) {
        snprintf(line, sizeof(line), "ERR %s %s", status, args[3]);
        out_add(out, line);
        return out->count - before;
    }
    const char *err = "";
    long long value = apply_op(op, a, b, &err);
    if (err[0] != '\0') {
        snprintf(line, sizeof(line), "ERR %s", err);
        out_add(out, line);
        return out->count - before;
    }
    long long prev = 0;
    bool existed = store_get(store, name, &prev);
    hist_record(hist, "CALC", name, existed, prev);
    snprintf(line, sizeof(line), "CALC %s %s %s %s %lld", name, op, args[2], args[3], value);
    hist_annotate_text(hist, line);
    store_put(store, name, value);
    snprintf(line, sizeof(line), "OK CALC %s %lld", name, value);
    out_add(out, line);
    return out->count - before;
}

int cmd_conv(Store *store, History *hist, char **args, int argc, Output *out) {
    int before = out->count;
    char line[OUT_LINE];
    if (argc != 4) {
        out_add(out, "ERR ARG CONV");
        return out->count - before;
    }
    const char *name = args[0];
    const char *src = args[1];
    const char *dst = args[2];
    if (!is_name(name)) {
        snprintf(line, sizeof(line), "ERR NAME %s", name);
        out_add(out, line);
        return out->count - before;
    }
    const char *src_dim = "";
    const char *dst_dim = "";
    long long src_factor = 1;
    long long dst_factor = 1;
    if (!unit_lookup(src, &src_dim, &src_factor)) {
        snprintf(line, sizeof(line), "ERR UNIT %s", src);
        out_add(out, line);
        return out->count - before;
    }
    if (!unit_lookup(dst, &dst_dim, &dst_factor)) {
        snprintf(line, sizeof(line), "ERR UNIT %s", dst);
        out_add(out, line);
        return out->count - before;
    }
    if (strcmp(src_dim, dst_dim) != 0) {
        snprintf(line, sizeof(line), "ERR DIM %s %s", src, dst);
        out_add(out, line);
        return out->count - before;
    }
    long long value = 0;
    if (!parse_integer(args[3], &value)) {
        snprintf(line, sizeof(line), "ERR NUM %s", args[3]);
        out_add(out, line);
        return out->count - before;
    }
    long long result = trunc_div(value * src_factor, dst_factor);
    if (result > VALUE_LIMIT || result < -VALUE_LIMIT) {
        out_add(out, "ERR RANGE");
        return out->count - before;
    }
    long long prev = 0;
    bool existed = store_get(store, name, &prev);
    hist_record(hist, "CONV", name, existed, prev);
    snprintf(line, sizeof(line), "CONV %s %s %s %lld %lld", name, src, dst, value, result);
    hist_annotate_text(hist, line);
    store_put(store, name, result);
    snprintf(line, sizeof(line), "OK CONV %s %lld", name, result);
    out_add(out, line);
    return out->count - before;
}

#include "common.h"

void out_add(OutLines *out, const char *text) {
    if (out->count >= MAX_OUT_LINES) {
        return;
    }
    snprintf(out->line[out->count], MAX_OUT_WIDTH, "%s", text);
    out->count += 1;
}

void out_addf(OutLines *out, const char *format, ...) {
    va_list args;
    if (out->count >= MAX_OUT_LINES) {
        return;
    }
    va_start(args, format);
    vsnprintf(out->line[out->count], MAX_OUT_WIDTH, format, args);
    va_end(args);
    out->count += 1;
}

bool route(Engine *eng, const char *command, const PairList *pairs, OutLines *out, Fault *fault) {
    if (strcmp(command, "INIT") == 0) {
        return ops_init(eng, pairs, out, fault);
    }
    if (!eng->active) {
        return fault_set(fault, "ERR NO_INIT");
    }
    if (strcmp(command, "PLANT") == 0) {
        return ops_plant(eng, pairs, out, fault);
    }
    if (strcmp(command, "RAISE") == 0) {
        return ops_raise(eng, pairs, out, fault);
    }
    if (strcmp(command, "TEND") == 0) {
        return ops_tend(eng, pairs, out, fault);
    }
    if (strcmp(command, "ADVANCE") == 0) {
        return ops_advance(eng, pairs, out, fault);
    }
    if (strcmp(command, "SELL") == 0) {
        return ops_sell(eng, pairs, out, fault);
    }
    if (strcmp(command, "FILTER") == 0) {
        return srch_filter(eng->reg, pairs, out, fault);
    }
    if (strcmp(command, "REPORT") == 0) {
        return met_report(eng->reg, out, fault);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        int64_t steps = 0;
        int depth = 0;
        if (!lex_int(pairs, "steps", 1, 64, &steps, fault)) {
            return false;
        }
        depth = jrn_rollback(eng->log, eng->reg, steps);
        if (depth == 0) {
            return fault_set(fault, "ERR ROLLBACK_RANGE");
        }
        out_addf(out, "OK ROLLBACK steps=%" PRId64 " depth=%d tick=%" PRId64
                      " cash=%" PRId64,
                 steps, depth, eng->reg->tick, eng->reg->cash);
        return true;
    }
    return fault_set(fault, "ERR UNKNOWN_COMMAND");
}

int run_session(FILE *in, FILE *out_stream) {
    char line[MAX_LINE];
    Registry registry;
    Journal log;
    Engine eng;
    memset(&eng, 0, sizeof(Engine));
    memset(&registry, 0, sizeof(Registry));
    memset(&log, 0, sizeof(Journal));
    eng.reg = &registry;
    eng.log = &log;
    while (fgets(line, sizeof(line), in) != NULL) {
        char command[64];
        TokenList tokens;
        PairList pairs;
        OutLines out;
        Fault fault;
        int split = lex_split(line, command, &tokens, &fault);
        out.count = 0;
        if (split < 0) {
            fprintf(out_stream, "%s\n", fault.code);
            continue;
        }
        if (split == 0) {
            continue;
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            break;
        }
        if (!lex_pairs(&tokens, &pairs, &fault)) {
            fprintf(out_stream, "%s\n", fault.code);
            continue;
        }
        if (!route(&eng, command, &pairs, &out, &fault)) {
            fprintf(out_stream, "%s\n", fault.code);
            continue;
        }
        for (int slot = 0; slot < out.count; slot += 1) {
            fprintf(out_stream, "%s\n", out.line[slot]);
        }
    }
    return 0;
}

int main(void) {
    return run_session(stdin, stdout);
}

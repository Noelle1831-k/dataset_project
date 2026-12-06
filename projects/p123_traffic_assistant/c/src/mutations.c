#include "app.h"

void command_road(State *state, int argc, char **args, Output *out) {
    long long length = 0;
    long long quality = 0;
    Road road;
    if (!exact_args(argc, 5)) {
        output_add(out, "ERR ARGS");
        return;
    }
    if (!valid_id(args[0]) || !valid_id(args[1]) || !valid_id(args[2])) {
        output_add(out, "ERR ID");
        return;
    }
    if (!parse_integer(args[3], &length) || !parse_integer(args[4], &quality)) {
        output_add(out, "ERR NUM");
        return;
    }
    if (length < 1 || length > 100000 || quality < 0 || quality > 10000) {
        output_add(out, "ERR RANGE");
        return;
    }
    if (strcmp(args[1], args[2]) == 0) {
        output_add(out, "ERR SELF");
        return;
    }
    if (road_find(state, args[0]) != NULL) {
        output_add(out, "ERR DUP");
        return;
    }
    history_record(state, "ROAD", args[0], NULL);
    road = road_make(args[0], args[1], args[2], length, quality);
    if (!road_store(state, &road)) {
        output_add(out, "ERR LIMIT");
        return;
    }
    output_format(out, "OK ROAD %s", args[0]);
}

void command_flow(State *state, int argc, char **args, Output *out) {
    long long flow = 0;
    Road *road;
    if (!exact_args(argc, 2)) {
        output_add(out, "ERR ARGS");
        return;
    }
    if (!valid_id(args[0])) {
        output_add(out, "ERR ID");
        return;
    }
    if (!parse_integer(args[1], &flow)) {
        output_add(out, "ERR NUM");
        return;
    }
    if (flow < 0 || flow > 100000) {
        output_add(out, "ERR RANGE");
        return;
    }
    road = road_find(state, args[0]);
    if (road == NULL) {
        output_add(out, "ERR NOTFOUND");
        return;
    }
    history_record(state, "FLOW", args[0], road);
    road->flow = flow;
    output_format(out, "OK FLOW %s %lld", args[0], flow);
}

void command_accident(State *state, int argc, char **args, Output *out) {
    long long severity = 0;
    Road *road;
    if (!exact_args(argc, 2)) {
        output_add(out, "ERR ARGS");
        return;
    }
    if (!valid_id(args[0])) {
        output_add(out, "ERR ID");
        return;
    }
    if (!parse_integer(args[1], &severity)) {
        output_add(out, "ERR NUM");
        return;
    }
    if (severity < 0 || severity > 5) {
        output_add(out, "ERR RANGE");
        return;
    }
    road = road_find(state, args[0]);
    if (road == NULL) {
        output_add(out, "ERR NOTFOUND");
        return;
    }
    history_record(state, "ACCIDENT", args[0], road);
    road->accident = severity;
    output_format(out, "OK ACCIDENT %s %lld", args[0], severity);
}

void command_quality(State *state, int argc, char **args, Output *out) {
    long long quality = 0;
    Road *road;
    if (!exact_args(argc, 2)) {
        output_add(out, "ERR ARGS");
        return;
    }
    if (!valid_id(args[0])) {
        output_add(out, "ERR ID");
        return;
    }
    if (!parse_integer(args[1], &quality)) {
        output_add(out, "ERR NUM");
        return;
    }
    if (quality < 0 || quality > 10000) {
        output_add(out, "ERR RANGE");
        return;
    }
    road = road_find(state, args[0]);
    if (road == NULL) {
        output_add(out, "ERR NOTFOUND");
        return;
    }
    history_record(state, "QUALITY", args[0], road);
    road->quality = quality;
    output_format(out, "OK QUALITY %s %lld", args[0], quality);
}

void command_del(State *state, int argc, char **args, Output *out) {
    Road *road;
    if (!exact_args(argc, 1)) {
        output_add(out, "ERR ARGS");
        return;
    }
    if (!valid_id(args[0])) {
        output_add(out, "ERR ID");
        return;
    }
    road = road_find(state, args[0]);
    if (road == NULL) {
        output_add(out, "ERR NOTFOUND");
        return;
    }
    history_record(state, "DEL", args[0], road);
    road_remove(state, args[0]);
    output_format(out, "OK DEL %s", args[0]);
}

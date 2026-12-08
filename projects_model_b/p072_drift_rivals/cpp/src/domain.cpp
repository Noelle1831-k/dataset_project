#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

bool engine::is_car(const string &car) {
    return car == "AE86" || car == "S15" || car == "RX7" || car == "GT86" || car == "SUPRA";
}

Rival engine::make_rival(const Options &options) {
    require_exact(options, {"id", "car", "power", "control"});
    Rival rival;
    rival.id = parse_identifier(options.at("id"));
    rival.car = options.at("car");
    for (char &ch : rival.car) ch = static_cast<char>(toupper(ch));
    if (!is_car(rival.car)) throw CommandError("RANGE");
    rival.power = parse_integer(options.at("power"), 1, 600);
    rival.control = parse_integer(options.at("control"), 1, 100);
    return rival;
}

RunArgs engine::parse_run(const Options &options) {
    require_exact(options, {"id", "points", "combo", "clean"});
    RunArgs args;
    args.id = parse_identifier(options.at("id"));
    args.points = parse_integer(options.at("points"), 0, 10000);
    args.combo = parse_integer(options.at("combo"), 0, 200);
    args.clean = parse_flag(options.at("clean"));
    return args;
}

UpdateArgs engine::parse_update(const Options &options) {
    require_exact(options, {"id", "field", "value"});
    UpdateArgs args;
    args.id = parse_identifier(options.at("id"));
    args.field = options.at("field");
    if (args.field == "power") {
        args.value = parse_integer(options.at("value"), 1, 600);
    } else if (args.field == "control") {
        args.value = parse_integer(options.at("value"), 1, 100);
    } else {
        throw CommandError("RANGE");
    }
    return args;
}

i64 engine::score_run(i64 points, i64 combo, i64 control, bool clean) {
    i64 multiplier = 100 + combo + control / 10 + (clean ? 20 : 0);
    return points * multiplier / 100;
}

i64 engine::note_run(Rival &rival, i64 points, i64 combo, bool clean) {
    i64 score = score_run(points, combo, rival.control, clean);
    rival.runs += 1;
    rival.total += score;
    rival.last = score;
    if (score > rival.best) rival.best = score;
    return score;
}

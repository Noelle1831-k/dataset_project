#include "common.hpp"

#include <cstdio>

using namespace std;

namespace engine {

namespace {

i64 blend(i64 loValue, i64 hiValue, i64 loPos, i64 hiPos, i64 at) {
    return (loValue * (hiPos - at) + hiValue * (at - loPos)) / (hiPos - loPos);
}

bool anyUpdatable(const Fields &fields) {
    return hasKey(fields, "type") || hasKey(fields, "angle") || hasKey(fields, "opacity");
}

}  // namespace

Engine::Engine(Registry &registry, Journal &journal) : registry_(registry), journal_(journal) {}

Status Engine::define(const Fields &fields, string &out) {
    Status status = requireKeys(fields, {"id", "type", "angle"});
    if (status != Status::Ok) {
        return status;
    }
    string gid;
    string gtype;
    i64 angle = 0;
    status = parseId(fields, gid);
    if (status == Status::Ok) {
        status = parseType(fields, gtype);
    }
    if (status == Status::Ok) {
        status = parseIntField(fields, "angle", 0, 359, angle);
    }
    if (status != Status::Ok) {
        return status;
    }
    if (registry_.get(gid) != nullptr) {
        return Status::Duplicate;
    }
    journal_.record();
    registry_.add(Gradient(gid, gtype, angle));
    char buffer[192];
    snprintf(buffer, sizeof(buffer), "OK DEFINE id=%s type=%s angle=%lld stops=0",
             gid.c_str(), gtype.c_str(), static_cast<long long>(angle));
    out = buffer;
    return Status::Ok;
}

Status Engine::stop(const Fields &fields, string &out) {
    Status status = requireKeys(fields, {"id", "at", "color", "alpha"});
    if (status != Status::Ok) {
        return status;
    }
    string gid;
    i64 pos = 0;
    i64 rgb[3] = {0, 0, 0};
    i64 alpha = 0;
    status = parseId(fields, gid);
    if (status == Status::Ok) {
        status = parseIntField(fields, "at", 0, 10000, pos);
    }
    if (status == Status::Ok) {
        status = parseColor(fields, rgb);
    }
    if (status == Status::Ok) {
        status = parseIntField(fields, "alpha", 0, 255, alpha);
    }
    if (status != Status::Ok) {
        return status;
    }
    Gradient *gradient = registry_.get(gid);
    if (gradient == nullptr) {
        return Status::NotFound;
    }
    if (gradient->find(pos) == nullptr &&
        gradient->stops.size() >= static_cast<size_t>(16)) {
        return Status::Limit;
    }
    journal_.record();
    Stop value;
    value.pos = pos;
    value.r = rgb[0];
    value.g = rgb[1];
    value.b = rgb[2];
    value.alpha = alpha;
    gradient->putStop(value);
    char buffer[192];
    snprintf(buffer, sizeof(buffer), "OK STOP id=%s at=%lld stops=%lld",
             gid.c_str(), static_cast<long long>(pos),
             static_cast<long long>(gradient->stops.size()));
    out = buffer;
    return Status::Ok;
}

Status Engine::update(const Fields &fields, string &out) {
    Status status = requireKeys(fields, {"id"});
    if (status != Status::Ok) {
        return status;
    }
    string gid;
    status = parseId(fields, gid);
    if (status != Status::Ok) {
        return status;
    }
    if (!anyUpdatable(fields)) {
        return Status::BadArg;
    }
    Gradient *gradient = registry_.get(gid);
    if (gradient == nullptr) {
        return Status::NotFound;
    }
    string gtype = gradient->type;
    i64 angle = gradient->angle;
    i64 opacity = gradient->opacity;
    if (hasKey(fields, "type")) {
        status = parseType(fields, gtype);
        if (status != Status::Ok) {
            return status;
        }
    }
    if (hasKey(fields, "angle")) {
        status = parseIntField(fields, "angle", 0, 359, angle);
        if (status != Status::Ok) {
            return status;
        }
    }
    if (hasKey(fields, "opacity")) {
        status = parseIntField(fields, "opacity", 0, 100, opacity);
        if (status != Status::Ok) {
            return status;
        }
    }
    journal_.record();
    gradient->type = gtype;
    gradient->angle = angle;
    gradient->opacity = opacity;
    char buffer[192];
    snprintf(buffer, sizeof(buffer), "OK UPDATE id=%s type=%s angle=%lld opacity=%lld",
             gid.c_str(), gtype.c_str(), static_cast<long long>(angle),
             static_cast<long long>(opacity));
    out = buffer;
    return Status::Ok;
}

Status Engine::remove(const Fields &fields, string &out) {
    Status status = requireKeys(fields, {"id"});
    if (status != Status::Ok) {
        return status;
    }
    string gid;
    status = parseId(fields, gid);
    if (status != Status::Ok) {
        return status;
    }
    if (registry_.get(gid) == nullptr) {
        return Status::NotFound;
    }
    journal_.record();
    registry_.remove(gid);
    out = "OK REMOVE id=" + gid;
    return Status::Ok;
}

Status Engine::sample(const Fields &fields, string &out) {
    Status status = requireKeys(fields, {"id", "at"});
    if (status != Status::Ok) {
        return status;
    }
    string gid;
    i64 at = 0;
    status = parseId(fields, gid);
    if (status == Status::Ok) {
        status = parseIntField(fields, "at", 0, 10000, at);
    }
    if (status != Status::Ok) {
        return status;
    }
    Gradient *gradient = registry_.get(gid);
    if (gradient == nullptr) {
        return Status::NotFound;
    }
    const vector<Stop> &stops = gradient->stops;
    if (stops.empty()) {
        return Status::Empty;
    }
    const Stop *exact = gradient->find(at);
    i64 rgb[3] = {0, 0, 0};
    i64 alpha = 0;
    string mode;
    if (exact != nullptr) {
        rgb[0] = exact->r;
        rgb[1] = exact->g;
        rgb[2] = exact->b;
        alpha = exact->alpha;
        mode = "exact";
    } else if (at < stops.front().pos) {
        rgb[0] = stops.front().r;
        rgb[1] = stops.front().g;
        rgb[2] = stops.front().b;
        alpha = stops.front().alpha;
        mode = "clamp_lo";
    } else if (at > stops.back().pos) {
        rgb[0] = stops.back().r;
        rgb[1] = stops.back().g;
        rgb[2] = stops.back().b;
        alpha = stops.back().alpha;
        mode = "clamp_hi";
    } else {
        size_t index = 0;
        while (stops[index].pos <= at) {
            index += 1;
        }
        const Stop &low = stops[index - 1];
        const Stop &high = stops[index];
        rgb[0] = blend(low.r, high.r, low.pos, high.pos, at);
        rgb[1] = blend(low.g, high.g, low.pos, high.pos, at);
        rgb[2] = blend(low.b, high.b, low.pos, high.pos, at);
        alpha = blend(low.alpha, high.alpha, low.pos, high.pos, at);
        mode = "between";
    }
    char buffer[192];
    snprintf(buffer, sizeof(buffer), "OK SAMPLE id=%s at=%lld color=%s alpha=%lld mode=%s",
             gid.c_str(), static_cast<long long>(at), formatColor(rgb).c_str(),
             static_cast<long long>(alpha), mode.c_str());
    out = buffer;
    return Status::Ok;
}

Status Engine::rollback(const Fields &fields, string &out) {
    Status status = requireKeys(fields, {"n"});
    if (status != Status::Ok) {
        return status;
    }
    i64 steps = 0;
    status = parseIntField(fields, "n", 1, 1000, steps);
    if (status != Status::Ok) {
        return status;
    }
    i64 applied = journal_.rollback(steps);
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "OK ROLLBACK applied=%lld depth=%lld",
             static_cast<long long>(applied), static_cast<long long>(journal_.depth()));
    out = buffer;
    return Status::Ok;
}

}  // namespace engine

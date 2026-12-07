#include "common.hpp"

namespace engine {
namespace srch {

namespace {
const std::vector<std::string> FILTER_KEYS = {"kind", "maglo", "maghi", "declo", "dechi", "sort", "limit"};
const std::vector<std::string> TOP_KEYS = {"n", "metric"};
const std::vector<std::string> SORT_KEYS = {"mag", "ra", "id", "name"};
const std::vector<std::string> TOP_METRICS = {"bright", "dim", "north", "south"};

bool listed(const std::vector<std::string> &allowed, const std::string &value) {
    for (std::size_t i = 0; i < allowed.size(); ++i) {
        if (allowed[i] == value) {
            return true;
        }
    }
    return false;
}
}  // namespace

bool filter_less(const Entity &left, const Entity &right, const std::string &mode) {
    if (mode == "id") {
        return left.oid < right.oid;
    }
    if (mode == "name") {
        if (left.name != right.name) {
            return left.name < right.name;
        }
        return left.oid < right.oid;
    }
    if (mode == "ra") {
        if (left.ra != right.ra) {
            return left.ra < right.ra;
        }
        return left.oid < right.oid;
    }
    if (left.mag != right.mag) {
        return left.mag < right.mag;
    }
    return left.oid < right.oid;
}

bool rank_less(const Entity &left, const Entity &right, const std::string &metric) {
    if (metric == "dim") {
        if (left.mag != right.mag) {
            return left.mag > right.mag;
        }
        return left.oid < right.oid;
    }
    if (metric == "north") {
        if (left.dec != right.dec) {
            return left.dec > right.dec;
        }
        return left.oid < right.oid;
    }
    if (metric == "south") {
        if (left.dec != right.dec) {
            return left.dec < right.dec;
        }
        return left.oid < right.oid;
    }
    if (left.mag != right.mag) {
        return left.mag < right.mag;
    }
    return left.oid < right.oid;
}

FilterSpec parse_filter(const std::vector<std::string> &tokens) {
    std::map<std::string, std::string> pairs = lex::parse_pairs(tokens, FILTER_KEYS);
    FilterSpec spec;
    if (pairs.count("kind") != 0) {
        spec.has_kind = true;
        spec.kind = lex::decode_kind(pairs.at("kind"));
    }
    if (pairs.count("maglo") != 0) {
        spec.maglo = lex::decode_int(pairs.at("maglo"), MAG_MIN, MAG_MAX);
    }
    if (pairs.count("maghi") != 0) {
        spec.maghi = lex::decode_int(pairs.at("maghi"), MAG_MIN, MAG_MAX);
    }
    if (pairs.count("declo") != 0) {
        spec.declo = lex::decode_int(pairs.at("declo"), DEC_MIN, DEC_MAX);
    }
    if (pairs.count("dechi") != 0) {
        spec.dechi = lex::decode_int(pairs.at("dechi"), DEC_MIN, DEC_MAX);
    }
    if (pairs.count("sort") != 0) {
        spec.mode = pairs.at("sort");
    }
    if (!listed(SORT_KEYS, spec.mode)) {
        fail("ARG");
    }
    if (pairs.count("limit") != 0) {
        spec.limit = lex::decode_int(pairs.at("limit"), 1, LIMIT_MAX);
    }
    if (spec.maglo > spec.maghi || spec.declo > spec.dechi) {
        fail("RANGE");
    }
    return spec;
}

std::vector<Entity> apply_filter(const reg::Registry &registry, const FilterSpec &spec) {
    std::vector<Entity> hits;
    std::vector<Entity> all = registry.all_entities();
    for (std::size_t i = 0; i < all.size(); ++i) {
        const Entity &ent = all[i];
        if (spec.has_kind && ent.kind != spec.kind) {
            continue;
        }
        if (ent.mag < spec.maglo || ent.mag > spec.maghi) {
            continue;
        }
        if (ent.dec < spec.declo || ent.dec > spec.dechi) {
            continue;
        }
        hits.push_back(ent);
    }
    std::sort(hits.begin(), hits.end(), [&spec](const Entity &left, const Entity &right) {
        return filter_less(left, right, spec.mode);
    });
    return hits;
}

std::vector<std::string> run_filter(const reg::Registry &registry,
                                    const std::vector<std::string> &tokens) {
    FilterSpec spec = parse_filter(tokens);
    std::vector<Entity> hits = apply_filter(registry, spec);
    std::size_t shown = hits.size();
    if (spec.limit < static_cast<i64>(shown)) {
        shown = static_cast<std::size_t>(spec.limit);
    }
    std::vector<std::string> lines;
    lines.push_back("OK FILTER matched=" + itos(static_cast<i64>(hits.size()))
                    + " shown=" + itos(static_cast<i64>(shown)));
    for (std::size_t i = 0; i < shown; ++i) {
        lines.push_back(dom::render_row(hits[i]));
    }
    lines.push_back("END FILTER");
    return lines;
}

std::vector<Entity> rank_entities(const reg::Registry &registry, const std::string &metric) {
    std::vector<Entity> ranked = registry.all_entities();
    std::sort(ranked.begin(), ranked.end(), [&metric](const Entity &left, const Entity &right) {
        return rank_less(left, right, metric);
    });
    return ranked;
}

std::vector<std::string> run_top(const reg::Registry &registry,
                                 const std::vector<std::string> &tokens) {
    std::map<std::string, std::string> pairs = lex::parse_pairs(tokens, TOP_KEYS);
    lex::require_keys(pairs, TOP_KEYS);
    i64 count = lex::decode_int(pairs.at("n"), 1, TOP_MAX);
    std::string metric = pairs.at("metric");
    if (!listed(TOP_METRICS, metric)) {
        fail("ARG");
    }
    if (registry.size() == 0) {
        fail("EMPTY");
    }
    std::vector<Entity> ranked = rank_entities(registry, metric);
    std::size_t shown = ranked.size();
    if (count < static_cast<i64>(shown)) {
        shown = static_cast<std::size_t>(count);
    }
    std::vector<std::string> lines;
    lines.push_back("OK TOP n=" + itos(count) + " shown=" + itos(static_cast<i64>(shown)));
    for (std::size_t i = 0; i < shown; ++i) {
        lines.push_back("RANK pos=" + itos(static_cast<i64>(i) + 1)
                        + " id=" + ranked[i].oid + " mag=" + itos(ranked[i].mag));
    }
    lines.push_back("END TOP");
    return lines;
}

}  // namespace srch
}  // namespace engine

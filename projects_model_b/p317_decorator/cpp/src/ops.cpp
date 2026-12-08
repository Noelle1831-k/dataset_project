#include "common.hpp"

#include <cctype>

namespace engine {

namespace {

std::string upper(std::string text) {
    for (char& ch : text) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return text;
}

std::string lower(std::string text) {
    for (char& ch : text) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return text;
}

}  // namespace

Engine::Engine(Registry& registry, JournalLog& journal)
    : registry_(registry), journal_(journal) {}

Reply Engine::run(const std::string& line) {
    try {
        const std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            return Reply{"OK", {}};
        }
        const std::string command = decode_command(tokens[0]);
        const std::vector<std::string> args(tokens.begin() + 1, tokens.end());
        if (command == "DEFINE") {
            return do_define(args);
        }
        if (command == "FRAME") {
            return do_frame(args);
        }
        if (command == "APPLY") {
            return do_apply(args);
        }
        if (command == "CUSTOMIZE") {
            return do_customize(args);
        }
        if (command == "ROLLBACK") {
            return do_rollback(args);
        }
        if (command == "FILTER") {
            return do_filter(args);
        }
        if (command == "REPORT") {
            return do_report(args);
        }
        return Reply{"UNKNOWN_CMD", {}};
    } catch (const ProtocolError& err) {
        return Reply{err.code(), {}};
    }
}

Reply Engine::do_define(const std::vector<std::string>& args) {
    expect_arity(args, 5, 5);
    const std::string ident = decode_word(args[0]);
    const std::string kind = upper(decode_word(args[1], 8));
    if (!known_kind(kind)) {
        throw ProtocolError("BAD_ARG");
    }
    const i64 width = decode_int_in(args[2], MIN_SIDE, MAX_SIDE);
    const i64 height = decode_int_in(args[3], MIN_SIDE, MAX_SIDE);
    const i64 ink = decode_int_in(args[4], MIN_INK, MAX_INK);
    const Motif& motif = registry_.add_motif(Motif{ident, kind, width, height, ink});
    return Reply{"OK", {"OK DEFINE id=" + ident + " kind=" + kind +
                            " w=" + std::to_string(width) +
                            " h=" + std::to_string(height) +
                            " ink=" + std::to_string(ink) +
                            " area=" + std::to_string(motif.area())}};
}

Reply Engine::do_frame(const std::vector<std::string>& args) {
    expect_arity(args, 3, 3);
    const std::string name = decode_word(args[0]);
    const i64 width = decode_int_in(args[1], MIN_SIDE, MAX_SIDE);
    const i64 height = decode_int_in(args[2], MIN_SIDE, MAX_SIDE);
    const Panel& panel = registry_.add_panel(name, width, height);
    return Reply{"OK", {"OK FRAME panel=" + name + " w=" + std::to_string(width) +
                            " h=" + std::to_string(height) +
                            " area=" + std::to_string(panel.area())}};
}

Reply Engine::do_apply(const std::vector<std::string>& args) {
    expect_arity(args, 5, 5);
    Panel& panel = registry_.panel(decode_word(args[0]));
    const Motif& motif = registry_.motif(decode_word(args[1]));
    const i64 x = decode_int_in(args[2], 0, MAX_SIDE);
    const i64 y = decode_int_in(args[3], 0, MAX_SIDE);
    const i64 scale = decode_int_in(args[4], MIN_SCALE, MAX_SCALE);
    const i64 eff_w = effective(motif.width, scale);
    const i64 eff_h = effective(motif.height, scale);
    if (!fits(panel.width, panel.height, x, y, eff_w, eff_h)) {
        throw ProtocolError("BAD_ARG");
    }
    if (panel.placements.size() >= MAX_SLOTS) {
        throw ProtocolError("LIMIT");
    }
    journal_.record(panel);
    const Placement placement{panel.next_slot, motif.ident, x, y, scale, motif.ink,
                              motif.width, motif.height};
    panel.placements.push_back(placement);
    panel.next_slot += 1;
    registry_.bump("applies");
    const i64 coverage = placement.area_bps() / panel.area();
    return Reply{"OK", {"OK APPLY panel=" + panel.name +
                            " slot=" + std::to_string(placement.slot) +
                            " motif=" + motif.ident + " x=" + std::to_string(x) +
                            " y=" + std::to_string(y) +
                            " scale=" + std::to_string(scale) +
                            " eff_w=" + std::to_string(eff_w) +
                            " eff_h=" + std::to_string(eff_h) +
                            " cov_bps=" + std::to_string(coverage)}};
}

Reply Engine::do_customize(const std::vector<std::string>& args) {
    expect_arity(args, 4, 4);
    Panel& panel = registry_.panel(decode_word(args[0]));
    const i64 slot = decode_int_in(args[1], 1, MAX_SIDE);
    const std::string field = lower(decode_word(args[2], 8));
    const std::size_t index = registry_.slot_index(panel, slot);
    const Placement placement = panel.placements[index];
    if (field == "remove") {
        journal_.record(panel);
        panel.placements.erase(panel.placements.begin() +
                               static_cast<std::ptrdiff_t>(index));
        registry_.bump("removes");
        return Reply{"OK", {"OK CUSTOMIZE panel=" + panel.name +
                                " slot=" + std::to_string(slot) +
                                " field=remove remaining=" +
                                std::to_string(panel.placements.size())}};
    }
    Placement updated = placement;
    i64 value = 0;
    if (field == "ink") {
        value = decode_int_in(args[3], MIN_INK, MAX_INK);
        updated.ink = value;
    } else if (field == "scale") {
        value = decode_int_in(args[3], MIN_SCALE, MAX_SCALE);
        updated.scale = value;
    } else if (field == "x") {
        value = decode_int_in(args[3], 0, MAX_SIDE);
        updated.x = value;
    } else if (field == "y") {
        value = decode_int_in(args[3], 0, MAX_SIDE);
        updated.y = value;
    } else {
        throw ProtocolError("BAD_ARG");
    }
    if (!fits(panel.width, panel.height, updated.x, updated.y,
              updated.eff_width(), updated.eff_height())) {
        throw ProtocolError("BAD_ARG");
    }
    journal_.record(panel);
    panel.placements[index] = updated;
    registry_.bump("customizes");
    return Reply{"OK", {"OK CUSTOMIZE panel=" + panel.name +
                            " slot=" + std::to_string(slot) + " field=" + field +
                            " value=" + std::to_string(value) +
                            " eff_w=" + std::to_string(updated.eff_width()) +
                            " eff_h=" + std::to_string(updated.eff_height())}};
}

Reply Engine::do_rollback(const std::vector<std::string>& args) {
    expect_arity(args, 2, 2);
    Panel& panel = registry_.panel(decode_word(args[0]));
    const i64 steps = decode_int_in(args[1], 1, MAX_SIDE);
    const std::size_t reverted = journal_.rollback(panel, steps);
    registry_.bump("rollbacks");
    return Reply{"OK", {"OK ROLLBACK panel=" + panel.name +
                            " reverted=" + std::to_string(reverted) +
                            " depth=" + std::to_string(journal_.levels(panel.name)) +
                            " placements=" + std::to_string(panel.placements.size())}};
}

Reply Engine::do_filter(const std::vector<std::string>& args) {
    expect_arity(args, 1, 3);
    const std::string kind = upper(decode_word(args[0], 8));
    if (kind != "ANY" && !known_kind(kind)) {
        throw ProtocolError("BAD_ARG");
    }
    const i64 low = args.size() > 1 ? decode_int_in(args[1], MIN_INK, MAX_INK) : MIN_INK;
    const i64 high = args.size() > 2 ? decode_int_in(args[2], MIN_INK, MAX_INK) : MAX_INK;
    if (low > high) {
        throw ProtocolError("BAD_ARG");
    }
    const std::vector<Motif> motifs = filter_motifs(registry_.library(), kind, low, high);
    std::vector<std::string> lines{"OK FILTER kind=" + kind +
                                   " min_ink=" + std::to_string(low) +
                                   " max_ink=" + std::to_string(high) +
                                   " count=" + std::to_string(motifs.size())};
    for (const Motif& motif : motifs) {
        lines.push_back(render_motif(motif));
    }
    return Reply{motifs.empty() ? "EMPTY" : "OK", lines};
}

Reply Engine::do_report(const std::vector<std::string>& args) {
    expect_arity(args, 1, 2);
    Panel& panel = registry_.panel(decode_word(args[0]));
    i64 top_k = 3;
    if (args.size() > 1) {
        top_k = decode_int_in(args[1], -MAX_SIDE, MAX_SIDE);
        top_k = std::min<i64>(10, std::max<i64>(1, top_k));
    }
    const std::vector<std::string> lines =
        report_lines(panel, static_cast<std::size_t>(top_k));
    return Reply{panel.placements.empty() ? "EMPTY" : "OK", lines};
}

}  // namespace engine

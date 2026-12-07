#include "app.hpp"

SelectResult query_select(const Store &st, bool filtered, const std::string &lo_tok, const std::string &hi_tok)
{
    SelectResult result;
    result.code = 0;
    int lo = DUR_MIN;
    int hi = DUR_MAX;
    if (filtered) {
        int parsed_lo = 0;
        int parsed_hi = 0;
        if (!parse_int(lo_tok, parsed_lo) || !parse_int(hi_tok, parsed_hi)) {
            result.code = 1;
            return result;
        }
        if (parsed_lo > parsed_hi || parsed_hi < DUR_MIN || parsed_lo > DUR_MAX) {
            result.code = 2;
            return result;
        }
        lo = parsed_lo;
        hi = parsed_hi;
    }
    for (size_t pos = 0; pos < st.events.size(); ++pos) {
        const Note &ev = st.events[pos];
        if (ev.dur < lo || ev.dur > hi) {
            continue;
        }
        result.rows.push_back(static_cast<int>(pos));
    }
    return result;
}

std::string query_render(const Store &st, const std::vector<int> &rows)
{
    std::string out = "CNT " + std::to_string(rows.size());
    for (size_t i = 0; i < rows.size(); ++i) {
        int pos = rows[i];
        const Note &ev = st.events[static_cast<size_t>(pos)];
        out += "\nROW " + std::to_string(pos) + " " + ev.id + " " + std::to_string(ev.pitch) + " " +
               std::to_string(ev.dur) + " " + std::to_string(ev.vel) + " " +
               std::to_string(note_score(st, ev));
    }
    return out;
}

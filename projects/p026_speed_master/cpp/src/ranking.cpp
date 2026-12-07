#include "app.hpp"

namespace sm {

bool comesBefore(const std::pair<long long, std::string> &left,
                 const std::pair<long long, std::string> &right) {
    if (left.first != right.first) {
        return left.first < right.first;
    }
    return left.second < right.second;
}

std::vector<std::pair<long long, std::string> >
rankEntries(const std::vector<std::pair<long long, std::string> > &entries) {
    std::vector<std::pair<long long, std::string> > ranked;
    for (std::size_t i = 0; i < entries.size(); i += 1) {
        std::pair<long long, std::string> entry = entries[i];
        std::size_t slot = ranked.size();
        while (slot > 0 && comesBefore(entry, ranked[slot - 1])) {
            slot -= 1;
        }
        ranked.insert(ranked.begin() + static_cast<long>(slot), entry);
    }
    return ranked;
}

std::vector<std::pair<int, std::pair<long long, std::string> > >
topK(const std::vector<std::pair<long long, std::string> > &ranked, int limit) {
    std::vector<std::pair<int, std::pair<long long, std::string> > > picked;
    for (std::size_t position = 0; position < ranked.size(); position += 1) {
        if (static_cast<int>(position) >= limit) {
            break;
        }
        picked.push_back(std::make_pair(static_cast<int>(position + 1), ranked[position]));
    }
    return picked;
}

std::vector<std::string> cmdBest(Store &store, UndoStack &stack,
                                 const std::vector<std::string> &tokens) {
    (void)stack;
    std::vector<std::string> reply;
    if (tokens.size() != 2) {
        reply.push_back("ERR ARGS");
        return reply;
    }
    std::string tid;
    std::string err;
    if (!parseIdArg(tokens, 1, tid, err)) {
        reply.push_back(err);
        return reply;
    }
    if (store.findTrack(tid) == NULL) {
        reply.push_back("ERR NO_TRACK");
        return reply;
    }
    std::vector<std::pair<long long, std::string> > entries = trackEntries(store, tid);
    std::vector<std::pair<long long, std::string> > ranked = rankEntries(entries);
    reply.push_back("BEST " + tid + " " + std::to_string(ranked.size()));
    std::vector<std::pair<int, std::pair<long long, std::string> > > winners =
        topK(ranked, TOP_LIMIT);
    for (std::size_t i = 0; i < winners.size(); i += 1) {
        std::string row = "R " + std::to_string(winners[i].first);
        row += " " + winners[i].second.second;
        row += " " + std::to_string(winners[i].second.first);
        reply.push_back(row);
    }
    return reply;
}

}  // namespace sm

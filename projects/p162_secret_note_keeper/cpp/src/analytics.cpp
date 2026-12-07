#include "app.hpp"

std::string meanPrio(int total, int count) {
    if (count == 0) {
        return "-";
    }
    return std::to_string(total / count);
}

std::string medianPrio(std::vector<int> values) {
    if (values.empty()) {
        return "-";
    }
    std::sort(values.begin(), values.end());
    int index = ((int)values.size() - 1) / 2;
    return std::to_string(values[(std::size_t)index]);
}

std::string topBook(Vault &vault, int &count) {
    std::vector<std::string> ids;
    for (std::size_t i = 0; i < vault.books.size(); ++i) {
        ids.push_back(vault.books[i].bid);
    }
    std::sort(ids.begin(), ids.end());
    std::string best = "-";
    int bestCount = 0;
    for (std::size_t i = 0; i < ids.size(); ++i) {
        int current = bookActiveCount(vault, ids[i]);
        if (current > bestCount) {
            best = ids[i];
            bestCount = current;
        }
    }
    count = bestCount;
    return best;
}

std::vector<std::string> opStats(Vault &vault, const std::vector<std::string> &tokens) {
    std::vector<std::string> lines;
    if (tokens.size() != 1) {
        lines.push_back("ERR ARG");
        return lines;
    }
    std::vector<Note *> active = activeNotes(vault);
    int totalPrio = 0;
    int totalBytes = 0;
    int longest = 0;
    std::vector<int> prios;
    for (std::size_t i = 0; i < active.size(); ++i) {
        Note *note = active[i];
        totalPrio += note->prio;
        prios.push_back(note->prio);
        int size = note->size();
        totalBytes += size;
        if (size > longest) {
            longest = size;
        }
    }
    int deleted = (int)vault.notes.size() - (int)active.size();
    int topCount = 0;
    std::string book = topBook(vault, topCount);
    std::string row = "STATS " + std::to_string(vault.books.size()) + " " +
                      std::to_string(active.size()) + " " + std::to_string(deleted) + " " +
                      std::to_string(totalPrio) + " " + meanPrio(totalPrio, (int)active.size()) +
                      " " + medianPrio(prios) + " " + std::to_string(longest) + " " +
                      std::to_string(totalBytes) + " " + book + " " + std::to_string(topCount);
    lines.push_back(row);
    return lines;
}

#include "app.hpp"

#include <iostream>

std::vector<std::string> stats_report(Vault &vault,
                                     const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 1) {
        out.push_back(ERR_ARGS);
        return out;
    }
    std::vector<Volume *> vols = sorted_volumes(vault);
    std::pair<long long, long long> sums = vault_totals(vols);
    Volume *best = rank_best(vols);
    std::string best_id = "-";
    if (best != NULL) {
        best_id = best->vid;
    }
    out.push_back("STATS volumes=" + std::to_string(vols.size()) +
                  " snaps=" + std::to_string(vault.count_snaps()) +
                  " logical=" + std::to_string(sums.first) +
                  " stored=" + std::to_string(sums.second) +
                  " best=" + best_id);
    for (std::size_t i = 0; i < vols.size(); ++i) {
        out.push_back(volume_line(*vols[i], best));
    }
    return out;
}

std::vector<std::string> dispatch_command(Vault &vault, History &history,
                                          const std::vector<std::string> &tokens) {
    std::string cmd = command_of(tokens);
    if (cmd == "CREATE") {
        return create_volume(vault, history, tokens);
    }
    if (cmd == "BACKUP") {
        return take_backup(vault, history, tokens);
    }
    if (cmd == "SNAP") {
        return explicit_snap(vault, history, tokens);
    }
    if (cmd == "RESTORE") {
        return restore_simulation(vault, tokens);
    }
    if (cmd == "UNDO") {
        if (tokens.size() != 1) {
            std::vector<std::string> out;
            out.push_back(ERR_ARGS);
            return out;
        }
        return undo_last(vault, history);
    }
    if (cmd == "LIST") {
        return list_snapshots(vault, tokens);
    }
    if (cmd == "STATS") {
        return stats_report(vault, tokens);
    }
    std::vector<std::string> out;
    out.push_back(ERR_CMD);
    return out;
}

int main(void) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(NULL);
    Vault vault;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1);
        }
        std::vector<std::string> tokens = split_tokens(line);
        if (tokens.empty()) {
            continue;
        }
        if (command_of(tokens) == "QUIT") {
            break;
        }
        std::vector<std::string> chunks = dispatch_command(vault, history, tokens);
        for (std::size_t i = 0; i < chunks.size(); ++i) {
            std::cout << chunks[i] << "\n";
        }
    }
    return 0;
}

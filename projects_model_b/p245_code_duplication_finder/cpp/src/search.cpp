#include "common.hpp"

using namespace std;

namespace engine {

ScanResult detect_blocks(const vector<SourceFile> &files, int min_len,
                         int limit, const Repository &repo) {
    ScanResult result;
    for (size_t left = 0; left < files.size(); ++left) {
        const SourceFile &a = files[left];
        for (size_t right = left + 1; right < files.size(); ++right) {
            const SourceFile &b = files[right];
            for (size_t p = 0; p < a.token_ids.size(); ++p) {
                for (size_t q = 0; q < b.token_ids.size(); ++q) {
                    if (a.token_ids[p] != b.token_ids[q]) continue;
                    if (p > 0 && q > 0 &&
                        a.token_ids[p - 1] == b.token_ids[q - 1]) {
                        continue;
                    }
                    int run = 1;
                    while (p + static_cast<size_t>(run) < a.token_ids.size() &&
                           q + static_cast<size_t>(run) < b.token_ids.size() &&
                           a.token_ids[p + static_cast<size_t>(run)] ==
                               b.token_ids[q + static_cast<size_t>(run)]) {
                        ++run;
                    }
                    if (run < min_len) continue;
                    if (static_cast<int>(result.blocks.size()) >= limit) {
                        result.truncated = true;
                        continue;
                    }
                    Block block;
                    block.length = run;
                    block.a_name = a.name;
                    block.a_line = static_cast<int>(p) + 1;
                    block.b_name = b.name;
                    block.b_line = static_cast<int>(q) + 1;
                    block.first_token = repo.word(a.token_ids[p]);
                    result.blocks.push_back(block);
                }
            }
        }
    }
    return result;
}

vector<Block> filter_blocks(const vector<Block> &blocks,
                            const string &name, int min_len) {
    vector<Block> chosen;
    for (const Block &block : blocks) {
        const bool touches = block.a_name == name || block.b_name == name;
        if (touches && block.length >= min_len) chosen.push_back(block);
    }
    sort(chosen.begin(), chosen.end(), block_less);
    return chosen;
}

vector<Block> top_blocks(const vector<Block> &blocks, int top) {
    vector<Block> ordered = blocks;
    sort(ordered.begin(), ordered.end(), block_less);
    const size_t keep = static_cast<size_t>(top);
    if (ordered.size() > keep) ordered.resize(keep);
    return ordered;
}

}  // namespace engine

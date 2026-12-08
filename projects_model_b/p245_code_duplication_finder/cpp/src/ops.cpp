#include "common.hpp"

using namespace std;

namespace engine {

namespace {

const vector<string> FILE_TOKENS = {"file", "tokens"};
const vector<string> FILE_ONLY = {"file"};
const vector<string> NO_KEYS = {};

}  // namespace

OperationEngine::OperationEngine(Repository &repo, JournalLog &journal)
    : repo_(repo), journal_(journal) {}

void OperationEngine::invalidate() {
    blocks_.clear();
    scan_min_ = 0;
    truncated_ = false;
}

vector<int> OperationEngine::token_ids(const string &raw) {
    const vector<string> words = parse_tokens(raw, MAX_TOKENS);
    vector<int> ids;
    bool overflow = false;
    for (const string &word : words) {
        int ident = -1;
        if (!repo_.intern(word, ident)) overflow = true;
        ids.push_back(ident);
    }
    if (overflow) throw Fault{Status::Range};
    return ids;
}

vector<string> OperationEngine::handle_register(const vector<string> &args) {
    unordered_map<string, string> fields;
    read_pairs(args, FILE_TOKENS, FILE_TOKENS, fields);
    const string name = parse_name(fields.at("file"));
    if (repo_.has(name)) throw Fault{Status::Duplicate};
    if (repo_.size() >= MAX_FILES) throw Fault{Status::Range};
    const vector<int> ids = token_ids(fields.at("tokens"));
    journal_.record("REGISTER", name, {});
    repo_.add(make_source_file(name, ids));
    invalidate();
    return {"OK REGISTER file=" + name + " tokens=" + to_string(ids.size())};
}

vector<string> OperationEngine::handle_update(const vector<string> &args) {
    unordered_map<string, string> fields;
    read_pairs(args, FILE_TOKENS, FILE_TOKENS, fields);
    const string name = parse_name(fields.at("file"));
    const SourceFile *entry = repo_.get(name);
    if (entry == nullptr) throw Fault{Status::NotFound};
    const vector<int> ids = token_ids(fields.at("tokens"));
    journal_.record("UPDATE", name, entry->token_ids);
    repo_.set_tokens(name, ids);
    invalidate();
    return {"OK UPDATE file=" + name + " tokens=" + to_string(ids.size())};
}

vector<string> OperationEngine::handle_remove(const vector<string> &args) {
    unordered_map<string, string> fields;
    read_pairs(args, FILE_ONLY, FILE_ONLY, fields);
    const string name = parse_name(fields.at("file"));
    const SourceFile *entry = repo_.get(name);
    if (entry == nullptr) throw Fault{Status::NotFound};
    journal_.record("REMOVE", name, entry->token_ids);
    repo_.drop(name);
    invalidate();
    return {"OK REMOVE file=" + name};
}

vector<string> OperationEngine::handle_scan(const vector<string> &args) {
    unordered_map<string, string> fields;
    read_pairs(args, {"minlen"}, NO_KEYS, fields);
    const int size = static_cast<int>(parse_optional(
        fields, "minlen", DEFAULT_MIN_BLOCK, MIN_BLOCK, MAX_MIN_BLOCK));
    const vector<SourceFile> files = repo_.files_in_order();
    ScanResult result = detect_blocks(files, size, MAX_BLOCK_RECORDS, repo_);
    blocks_ = result.blocks;
    truncated_ = result.truncated;
    scan_min_ = size;
    const size_t pairs = files.size() * (files.size() - 1) / 2;
    return {"OK SCAN files=" + to_string(files.size()) +
            " pairs=" + to_string(pairs) +
            " blocks=" + to_string(blocks_.size()) +
            " truncated=" + to_string(truncated_ ? 1 : 0)};
}

vector<string> OperationEngine::handle_filter(const vector<string> &args) {
    if (scan_min_ == 0) throw Fault{Status::NoScan};
    unordered_map<string, string> fields;
    read_pairs(args, {"file", "minlen"}, FILE_ONLY, fields);
    const string name = parse_name(fields.at("file"));
    if (!repo_.has(name)) throw Fault{Status::NotFound};
    const int size = static_cast<int>(parse_optional(
        fields, "minlen", scan_min_, MIN_BLOCK, MAX_MIN_BLOCK));
    const vector<Block> chosen = filter_blocks(blocks_, name, size);
    vector<string> lines;
    lines.push_back("OK FILTER file=" + name + " minlen=" + to_string(size) +
                    " blocks=" + to_string(chosen.size()));
    for (const Block &block : chosen) lines.push_back(render_block(block));
    return lines;
}

vector<string> OperationEngine::handle_report(const vector<string> &args) {
    if (scan_min_ == 0) throw Fault{Status::NoScan};
    unordered_map<string, string> fields;
    read_pairs(args, {"top"}, NO_KEYS, fields);
    const int top = static_cast<int>(parse_optional(fields, "top", 5, 1, 50));
    const vector<Block> chosen = top_blocks(blocks_, top);
    vector<string> lines;
    lines.push_back("OK REPORT top=" + to_string(top) +
                    " blocks=" + to_string(chosen.size()) +
                    " total=" + to_string(blocks_.size()));
    for (const Block &block : chosen) lines.push_back(render_block(block));
    return lines;
}

vector<string> OperationEngine::handle_rollback(const vector<string> &args) {
    unordered_map<string, string> fields;
    read_pairs(args, {"n"}, {"n"}, fields);
    if (journal_.depth() == 0) throw Fault{Status::Empty};
    const int count = static_cast<int>(parse_int(fields.at("n"), 1, MAX_HISTORY));
    if (count > journal_.depth()) throw Fault{Status::Range};
    const int remaining = journal_.rollback(count, repo_);
    invalidate();
    return {"OK ROLLBACK reverted=" + to_string(count) +
            " remaining=" + to_string(remaining) +
            " files=" + to_string(repo_.size())};
}

vector<string> OperationEngine::handle_metrics(const vector<string> &args) {
    unordered_map<string, string> fields;
    read_pairs(args, NO_KEYS, NO_KEYS, fields);
    if (scan_min_ == 0) throw Fault{Status::NoScan};
    return summarize(repo_.files_in_order(), blocks_);
}

}  // namespace engine

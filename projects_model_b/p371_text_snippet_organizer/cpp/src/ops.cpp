#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry *registry, JournalLog *journal)
    : registry_(registry), journal_(journal) {}

static int decode_steps(const unordered_map<string, string> &args) {
    if (!has_key(args, "steps")) {
        return 1;
    }
    const string raw = args.at("steps");
    if (raw.size() > 4) {
        throw CommandError(Status::BadArg);
    }
    for (char ch : raw) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            throw CommandError(Status::BadArg);
        }
    }
    int value = 0;
    for (char ch : raw) {
        value = value * 10 + (ch - '0');
    }
    if (value < 1 || value > 256) {
        throw CommandError(Status::BadArg);
    }
    return value;
}

vector<string> OperationEngine::register_snippet(
    const unordered_map<string, string> &args) {
    require_keys(args, {"id", "title", "body", "tags"}, {"desc"});
    vector<string> tags = normalize_tags(args.at("tags"));
    string desc = token_text(has_key(args, "desc") ? args.at("desc") : "-",
                             1, MAX_DESC);
    Snippet item = build_snippet(args.at("id"), args.at("title"),
                                 args.at("body"), desc, tags,
                                 registry_->next_seq());
    if (registry_->exists(item.id)) {
        throw CommandError(Status::Exists);
    }
    registry_->add(item);
    journal_->record(JournalKind::Register, item);
    return {"OK REGISTER " + item.id + " score=" + to_string(item.score)};
}

vector<string> OperationEngine::update_snippet(
    const unordered_map<string, string> &args) {
    require_keys(args, {"id"}, {"title", "body", "tags", "desc"});
    if (args.size() == 1) {
        throw CommandError(Status::BadArg);
    }
    Snippet old = registry_->get(args.at("id"));
    string title = token_text(has_key(args, "title") ? args.at("title") : old.title,
                             1, MAX_TITLE);
    string body = token_text(has_key(args, "body") ? args.at("body") : old.body,
                            1, MAX_BODY);
    string desc = token_text(has_key(args, "desc") ? args.at("desc") : old.desc,
                            1, MAX_DESC);
    vector<string> tags = has_key(args, "tags") ?
                          normalize_tags(args.at("tags")) : old.tags;
    Snippet candidate = build_snippet(old.id, title, body, desc, tags, old.seq);
    candidate.rev = old.rev + 1;
    registry_->replace(candidate);
    journal_->record(JournalKind::Update, old);
    return {"OK UPDATE " + candidate.id + " score=" + to_string(candidate.score) +
            " rev=" + to_string(candidate.rev)};
}

vector<string> OperationEngine::remove_snippet(
    const unordered_map<string, string> &args) {
    require_keys(args, {"id"});
    Snippet old = registry_->remove(args.at("id"));
    journal_->record(JournalKind::Remove, old);
    return {"OK REMOVE " + old.id};
}

vector<string> OperationEngine::rollback_snippet(
    const unordered_map<string, string> &args) {
    require_keys(args, {}, {"steps"});
    int applied = journal_->rollback(*registry_, decode_steps(args));
    return {"OK ROLLBACK steps=" + to_string(applied)};
}

vector<string> OperationEngine::search_snippets(
    const unordered_map<string, string> &args) {
    return run_search(registry_->all_items(), args);
}

vector<string> OperationEngine::report_snippets(
    const unordered_map<string, string> &args) {
    return build_report(registry_->all_items(), args);
}

vector<string> OperationEngine::inspect_snippet(
    const unordered_map<string, string> &args) {
    require_keys(args, {"id"});
    const Snippet &item = registry_->get(args.at("id"));
    ostringstream line;
    line << "SNIPPET id=" << item.id << " title=" << item.title
         << " body=" << item.body << " len=" << item.body.size()
         << " tags=" << item.tags_text() << " desc=" << item.desc
         << " score=" << item.score << " rev=" << item.rev
         << " seq=" << item.seq;
    return {line.str()};
}

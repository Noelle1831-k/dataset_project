#include "app.hpp"

using namespace std;

Summary::Summary(int count_total, int count_unique, const string &top_token) {
    total = count_total;
    unique_count = count_unique;
    top = top_token;
}

Summary summarize(const Dataset &dataset) {
    map<string, int> counts = dataset.token_counts();
    int total = dataset.total();
    int unique = (int)counts.size();
    string best = "-";
    int best_count = 0;
    for (map<string, int>::const_iterator it = counts.begin(); it != counts.end(); ++it) {
        if (it->second > best_count) {
            best = it->first;
            best_count = it->second;
        }
    }
    return Summary(total, unique, best);
}

vector<string> do_get(Store &store, const vector<string> &args) {
    if (args.size() != 1) {
        vector<string> lines;
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    string ds_id = args[0];
    if (!is_valid_id(ds_id)) {
        vector<string> lines;
        lines.push_back("ERR ARG");
        return lines;
    }
    Dataset *dataset = store.get(ds_id);
    if (dataset == nullptr) {
        vector<string> lines;
        lines.push_back("ERR NOENT");
        return lines;
    }
    Summary info = summarize(*dataset);
    vector<string> lines;
    lines.push_back("DATASET " + ds_id + " " + to_string(info.total) + " " +
                    to_string(info.unique_count) + " " + info.top);
    return lines;
}

vector<string> do_list(Store &store, const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 0) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    lines.push_back("COUNT " + to_string(store.count()));
    for (const string &ds_id : store.sorted_ids()) {
        Summary info = summarize(*store.get(ds_id));
        lines.push_back("ITEM " + ds_id + " " + to_string(info.total) + " " +
                        to_string(info.unique_count));
    }
    return lines;
}

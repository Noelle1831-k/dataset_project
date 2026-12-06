#include "app.hpp"

using namespace std;

string edge_key(const string &src, const string &dst) {
    string key = src;
    key.push_back('\x01');
    key += dst;
    return key;
}

void Graph::add_node(const string &id, const string &title,
                     const string &color, long long weight) {
    Node node;
    node.id = id;
    node.title = title;
    node.color = color;
    node.weight = weight;
    nodes[id] = node;
    out[id] = vector<string>();
    indeg[id] = 0;
}

void Graph::add_edge(const string &src, const string &dst,
                     const string &label, long long weight) {
    Edge edge;
    edge.src = src;
    edge.dst = dst;
    edge.label = label;
    edge.weight = weight;
    edges[edge_key(src, dst)] = edge;
    vector<string> &bucket = out[src];
    bucket.push_back(dst);
    sort(bucket.begin(), bucket.end());
    indeg[dst] += 1;
}

bool Graph::remove_edge(const string &src, const string &dst) {
    map<string, Edge>::iterator it = edges.find(edge_key(src, dst));
    if (it == edges.end()) {
        return false;
    }
    edges.erase(it);
    vector<string> &bucket = out[src];
    for (size_t i = 0; i < bucket.size(); ++i) {
        if (bucket[i] == dst) {
            bucket.erase(bucket.begin() + static_cast<long>(i));
            break;
        }
    }
    indeg[dst] -= 1;
    return true;
}

bool Graph::has_node(const string &id) const {
    return nodes.find(id) != nodes.end();
}

bool Graph::has_edge(const string &src, const string &dst) const {
    return edges.find(edge_key(src, dst)) != edges.end();
}

vector<string> Graph::node_ids() const {
    vector<string> ids;
    for (map<string, Node>::const_iterator it = nodes.begin(); it != nodes.end(); ++it) {
        ids.push_back(it->first);
    }
    return ids;
}

vector<string> Graph::edge_keys() const {
    vector<string> keys;
    for (map<string, Edge>::const_iterator it = edges.begin(); it != edges.end(); ++it) {
        keys.push_back(it->first);
    }
    return keys;
}

vector<string> Graph::incident_keys(const string &id) const {
    vector<string> found;
    for (map<string, Edge>::const_iterator it = edges.begin(); it != edges.end(); ++it) {
        if (it->second.src == id || it->second.dst == id) {
            found.push_back(it->first);
        }
    }
    return found;
}

int Graph::degree(const string &id) const {
    map<string, vector<string> >::const_iterator outIt = out.find(id);
    map<string, int>::const_iterator indegIt = indeg.find(id);
    int total = 0;
    if (outIt != out.end()) {
        total += static_cast<int>(outIt->second.size());
    }
    if (indegIt != indeg.end()) {
        total += indegIt->second;
    }
    return total;
}

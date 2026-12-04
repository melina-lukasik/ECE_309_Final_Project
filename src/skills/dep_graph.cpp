// src/skills/dep_graph.cpp — YOU IMPLEMENT. Spec §6.2.

#include "skills/dep_graph.h"
#include <algorithm>
#include <queue>
#include <unordered_set>

bool DepGraph::add_node(const std::string& name) {
    
    // Tries to insert a node with no requirements.
    // If it already exists, then emplace().second (emplace returns a pair i think) will return false.
    bool is_it_new = requires_.emplace(name, std::vector<std::string>{}).second;

    return is_it_new;
}

bool DepGraph::add_edge(const std::string& from, const std::string& to) {
    //TODO
    // Assuming FROM requires TO

    // from needs to already exist
    if(requires_.find(from) == requires_.end()){
        return false;
    }

    // Thank god for stackoverflow for letting me know std::find exists

    // Prevents duplicate edges from being made
    if(std::find(requires_[from].begin(), requires_[from].end(), to) != requires_[from].end()){
        return false;
    }

    // Add them to one another's vectors
    required_by_[to].push_back(from);
    requires_[from].push_back(to);

    return true;
}

bool DepGraph::has_node(const std::string& name) const {
    // TODO

    return requires_.find(name) != requires_.end();
}

std::size_t DepGraph::node_count() const noexcept {
    
    // Hope this works
    return requires_.size();
}

const std::vector<std::string>& DepGraph::requirements(const std::string& name) const {
    // TODO: return the stored list; for an unknown name return a reference
    // to an empty vector that outlives the call (e.g. a function-local
    // static const).

    // Find name and if it actually exists return its requirements vector
    auto location = requires_.find(name);
    if(location != requires_.end()){
        return location->second;
    }

    // Otherwise return this conveniently pre-written empty vector
    static const std::vector<std::string> kNone;
    return kNone;
}

bool DepGraph::order_from(const std::string& root, std::vector<std::string>* out,
                          std::string* error) const {
    // TODO: DFS with three colors (white / gray = on the current path /
    // black = finished). Spec §6.2 gives the exact error strings, and
    // Appendix D traces the diamond.
    // Clues:
    //  * Keep a vector<string> path of the gray nodes: push_back when a node
    //    turns gray, pop_back when it turns black. When an edge reaches a
    //    gray node x, the cycle is the part of path from x to the end, then
    //    x again. Check yourself with a>b, a>c, c>a: the answer is
    //    "cycle: a -> c -> a" (b is already finished and must not appear).
    //  * Append a node to *out when it turns BLACK (after its requirements),
    //    never when it turns gray.
    //  * Order of checks for each edge: missing node, then gray (cycle),
    //    then white (visit). Black: skip, that is not a cycle.
    //  * Separators are exactly " -> " (space, dash, greater-than, space).

    if(requires_.find(root) == requires_.end()){
        *error = "unknown: " + root;
        return false;
    }

    std::vector<std::string> path;
    std::unordered_map<std::string, int> colors; // 0 = white, 1 = gray, 2 = black
    out->clear();
    error->clear();

    // Call the recursive demon
    bool success = dfs(root, colors, path, out, error);
    if(!success){
        // error is already filled
        return false;
    }

    // out is already filled
    return true;
}

bool DepGraph::dfs(const std::string& node, std::unordered_map<std::string, int>& color,
                std::vector<std::string>& path, std::vector<std::string>* out,
                std::string* error) const
{
    // Push node back and make it gray
    path.push_back(node);
    color.emplace(node, 1);

    std::string y = node;
    
    // Loop that goes through all nodes x required by y
    for(auto x : requires_.find(y)->second){
        
        // y -> x

    // 1. `x` is not a node: fail with `missing: <x> (required by <y>)`.
    if(requires_.find(x) == requires_.end()){
        *error = "missing: " + x + " (required by " + y + ")";
        return false;
    }

    // 2. `x` is gray: it is on the current path, so this is a **cycle**.
    // Fail with `cycle: ` followed by the path from `x` to the current node, then `x` again, joined by ` -> `.
    if(color.find(x) != color.end() && color[x] == 1){
        *error = "cycle: ";
        // find the first instance of this current grey node and just loop back to x from it

        // iterator to x
        auto where = std::find(path.begin(), path.end(), x);
        // and back again
        for(auto i = where; i != path.end() ; i++){
            *error += *i + " -> ";
        }
        *error += x;
        return false;
    }

    // 3. `x` is white: visit it.
    if(color.find(x) == color.end()){
        if(!dfs(x, color, path, out, error)){
            // error already filled in
            return false;
        }
    }

    // 4. `x` is black: skip it. It is already finished, and this is *not* a cycle; diamonds reach the same node twice.
    
    }

    // Oh nice looks like everything passed This Recursion

    // Blacken node and obliterate it from the path
    path.pop_back();
    color.find(node)->second = 2;
    out->push_back(node);

    return true;
}

std::vector<std::string> DepGraph::dependents(const std::string& name) const {
    // TODO: BFS over the reversed edges.
    // Clues:
    //  * Mark `name` itself as seen before you start, so a cycle can't add
    //    it to the result.
    //  * The order is by (distance, name). Easiest: sort each BFS level
    //    alphabetically before appending it. Sorting the whole result by
    //    name alone loses the nearest-first order.
    //  * std::queue<std::pair<std::string, int>> (node, distance) works, or
    //    process one level (a vector) at a time.

    std::unordered_set<std::string> seen;
    std::queue<std::string> queue;
    std::vector<std::string> output;
    
    seen.insert(name);

    if(required_by_.find(name) == required_by_.end()){
        // If nothing requires it then nothing requires it
        return {};
    }

    // Build the first queue layer
    for(auto it : required_by_.find(name)->second){
        queue.push(it);
        seen.insert(it);
    }

    // Expunge the current queue layer (coincident with distance) while building the next
    // until of course there's nothing left to build
    while(!queue.empty()){
        std::vector<std::string> curr_layer;
        int curr_layer_size = queue.size();

        for(int i = 0; i < curr_layer_size; i++){
            auto front = queue.front();
            // Build the next queue layer
            if(required_by_.find(front) != required_by_.end()){
                for(auto it : required_by_.find(front)->second){
                    if(seen.count(it) == 0){
                        queue.push(it);
                        seen.insert(it);
                    }
                }
            }
            curr_layer.push_back(front);
            queue.pop();
        }

        // Sorts current layer and adds to output
        std::sort(curr_layer.begin(), curr_layer.end());
        output.insert(output.end(), curr_layer.begin(), curr_layer.end());        
    
    }

    return output;
}



#include "attack_path_analyzer.h"
#include <algorithm>
#include <queue>
#include <sstream>

AttackPathAnalyzer::AttackPathAnalyzer(BayesianInferenceEngine* inference_engine)
    : inference_engine_(inference_engine) {}

AttackPathAnalyzer::~AttackPathAnalyzer() = default;

void AttackPathAnalyzer::addEdge(const GraphEdge& edge) {
    adjacency_list_[edge.from].push_back(edge);
}

std::vector<std::string> AttackPathAnalyzer::findAttackPaths(
        const std::string& source,
        const std::string& target,
        int max_depth) {
    
    std::vector<std::string> result;
    std::vector<std::string> current_path;
    std::vector<std::vector<std::string>> all_paths;

    current_path.push_back(source);
    depthFirstSearch(source, target, current_path, all_paths, max_depth);

    for (const auto& path : all_paths) {
        std::stringstream ss;
        for (size_t i = 0; i < path.size(); ++i) {
            ss << path[i];
            if (i < path.size() - 1) ss << " -> ";
        }
        result.push_back(ss.str());
    }

    return result;
}

std::string AttackPathAnalyzer::findShortestPath(
        const std::string& source,
        const std::string& target) {
    
    // BFS to find shortest path
    std::queue<std::pair<std::string, std::vector<std::string>>> queue;
    std::map<std::string, bool> visited;

    queue.push({source, {source}});
    visited[source] = true;

    while (!queue.empty()) {
        auto [current, path] = queue.front();
        queue.pop();

        if (current == target) {
            std::stringstream ss;
            for (size_t i = 0; i < path.size(); ++i) {
                ss << path[i];
                if (i < path.size() - 1) ss << " -> ";
            }
            return ss.str();
        }

        auto neighbors = getNeighbors(current);
        for (const auto& neighbor : neighbors) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                std::vector<std::string> new_path = path;
                new_path.push_back(neighbor);
                queue.push({neighbor, new_path});
            }
        }
    }

    return ""; // No path found
}

double AttackPathAnalyzer::calculatePathRisk(const std::vector<std::string>& path) {
    if (path.empty()) return 0.0;

    // Risk accumulates along the path
    double cumulative_risk = 0.1; // Base risk

    for (size_t i = 0; i < path.size() - 1; ++i) {
        // Find edge weight
        auto it = adjacency_list_.find(path[i]);
        if (it != adjacency_list_.end()) {
            for (const auto& edge : it->second) {
                if (edge.to == path[i + 1]) {
                    cumulative_risk += edge.weight * 0.15;
                    break;
                }
            }
        }
    }

    return std::min(1.0, cumulative_risk);
}

std::vector<std::string> AttackPathAnalyzer::getNeighbors(const std::string& node) {
    std::vector<std::string> neighbors;
    auto it = adjacency_list_.find(node);
    if (it != adjacency_list_.end()) {
        for (const auto& edge : it->second) {
            neighbors.push_back(edge.to);
        }
    }
    return neighbors;
}

void AttackPathAnalyzer::depthFirstSearch(
        const std::string& current,
        const std::string& target,
        std::vector<std::string>& current_path,
        std::vector<std::vector<std::string>>& all_paths,
        int remaining_depth) {
    
    if (remaining_depth <= 0) {
        return;
    }

    if (current == target) {
        all_paths.push_back(current_path);
        return;
    }

    auto it = adjacency_list_.find(current);
    if (it != adjacency_list_.end()) {
        for (const auto& edge : it->second) {
            // Avoid cycles
            auto found = std::find(current_path.begin(), current_path.end(), edge.to);
            if (found == current_path.end()) {
                current_path.push_back(edge.to);
                depthFirstSearch(edge.to, target, current_path, all_paths, remaining_depth - 1);
                current_path.pop_back();
            }
        }
    }
}

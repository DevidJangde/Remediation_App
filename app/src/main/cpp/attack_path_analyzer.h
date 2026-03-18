#ifndef CYBER_DEFENSE_ATTACK_PATH_ANALYZER_H
#define CYBER_DEFENSE_ATTACK_PATH_ANALYZER_H

#include <string>
#include <vector>
#include <map>
#include "bayesian_inference.h"

struct GraphEdge {
    std::string from;
    std::string to;
    double weight;
    std::string edge_type;
};

class AttackPathAnalyzer {
public:
    explicit AttackPathAnalyzer(BayesianInferenceEngine* inference_engine);
    ~AttackPathAnalyzer();

    // Add edge to the attack graph
    void addEdge(const GraphEdge& edge);

    // Find all attack paths from source to target
    std::vector<std::string> findAttackPaths(
        const std::string& source,
        const std::string& target,
        int max_depth = 5
    );

    // Find shortest attack path (by hops)
    std::string findShortestPath(const std::string& source,
                                 const std::string& target);

    // Calculate path risk score
    double calculatePathRisk(const std::vector<std::string>& path);

    // Get all neighbors of a node
    std::vector<std::string> getNeighbors(const std::string& node);

private:
    std::map<std::string, std::vector<GraphEdge>> adjacency_list_;
    BayesianInferenceEngine* inference_engine_;

    // DFS helper for path finding
    void depthFirstSearch(
        const std::string& current,
        const std::string& target,
        std::vector<std::string>& current_path,
        std::vector<std::vector<std::string>>& all_paths,
        int remaining_depth
    );
};

#endif // CYBER_DEFENSE_ATTACK_PATH_ANALYZER_H

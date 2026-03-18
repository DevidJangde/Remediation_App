#include <vector>
#include <string>
#include <map>
#include <cmath>

namespace graph_ops {

struct GraphNode {
    std::string id;
    std::string label;
    int x, y;  // Layout coordinates
};

struct GraphMetrics {
    int node_count;
    int edge_count;
    double avg_connectivity;
    double density;
};

// Calculate graph metrics
GraphMetrics calculateGraphMetrics(
        const std::vector<GraphNode>& nodes,
        const std::map<std::string, std::vector<std::string>>& adjacency) {
    
    GraphMetrics metrics;
    metrics.node_count = nodes.size();
    
    int edge_count = 0;
    for (const auto& pair : adjacency) {
        edge_count += pair.second.size();
    }
    metrics.edge_count = edge_count;

    if (metrics.node_count > 0) {
        metrics.avg_connectivity = 
            static_cast<double>(edge_count) / metrics.node_count;
    }

    // Density = edges / (nodes * (nodes - 1))
    int max_edges = metrics.node_count * (metrics.node_count - 1);
    metrics.density = (max_edges > 0) 
        ? static_cast<double>(edge_count) / max_edges 
        : 0.0;

    return metrics;
}

// Simple force-directed layout calculation
void computeForceDirectedLayout(
        std::vector<GraphNode>& nodes,
        const std::map<std::string, std::vector<std::string>>& adjacency,
        int iterations = 50) {
    
    const double K = 50.0;  // Spring constant
    const double C = 0.1;   // Coulomb repulsion
    const int WIDTH = 1200;
    const int HEIGHT = 800;

    for (int iter = 0; iter < iterations; ++iter) {
        for (auto& node : nodes) {
            double fx = 0.0, fy = 0.0;

            // Repulsive forces from all nodes
            for (const auto& other : nodes) {
                if (node.id != other.id) {
                    double dx = node.x - other.x;
                    double dy = node.y - other.y;
                    double dist = std::sqrt(dx * dx + dy * dy);
                    
                    if (dist > 0.1) {
                        fx += (C * dx) / dist;
                        fy += (C * dy) / dist;
                    }
                }
            }

            // Attractive forces to connected nodes
            auto it = adjacency.find(node.id);
            if (it != adjacency.end()) {
                for (const auto& neighbor_id : it->second) {
                    for (const auto& other : nodes) {
                        if (other.id == neighbor_id) {
                            double dx = other.x - node.x;
                            double dy = other.y - node.y;
                            double dist = std::sqrt(dx * dx + dy * dy);
                            
                            if (dist > 0.1) {
                                fx += (K * dx * dist) / 100.0;
                                fy += (K * dy * dist) / 100.0;
                            }
                        }
                    }
                }
            }

            // Apply damping and update position
            const double damping = 0.9;
            node.x += static_cast<int>(fx * damping);
            node.y += static_cast<int>(fy * damping);

            // Boundary check
            node.x = std::max(0, std::min(WIDTH, node.x));
            node.y = std::max(0, std::min(HEIGHT, node.y));
        }
    }
}

} // namespace graph_ops

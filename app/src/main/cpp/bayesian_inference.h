#ifndef CYBER_DEFENSE_BAYESIAN_INFERENCE_H
#define CYBER_DEFENSE_BAYESIAN_INFERENCE_H

#include <string>
#include <vector>
#include <map>

struct BayesianNode {
    std::string id;
    double prior_probability;
    std::map<std::string, double> conditional_probabilities;
};

class BayesianInferenceEngine {
public:
    BayesianInferenceEngine();
    ~BayesianInferenceEngine();

    // Add a node to the Bayesian network
    void addNode(const BayesianNode& node);

    // Calculate posterior probability P(A|B)
    double calculatePosterior(const std::string& hypothesis,
                             const std::string& evidence,
                             double evidence_probability);

    // Calculate marginal probability
    double calculateMarginal(const std::string& variable);

    // Perform inference with multiple pieces of evidence
    double inferWithEvidenceSet(const std::string& hypothesis,
                               const std::vector<std::pair<std::string, bool>>& evidence_set);

    // Get posterior probability for a threat given vulnerabilities
    double getThreatProbability(const std::string& threat,
                               const std::vector<std::string>& vulnerabilities);

private:
    std::map<std::string, BayesianNode> network_;

    // Bayes' theorem: P(A|B) = P(B|A) * P(A) / P(B)
    double bayesTheorem(double likelihood, double prior, double marginal);
};

#endif // CYBER_DEFENSE_BAYESIAN_INFERENCE_H

#include "bayesian_inference.h"
#include <cmath>
#include <algorithm>

BayesianInferenceEngine::BayesianInferenceEngine() = default;

BayesianInferenceEngine::~BayesianInferenceEngine() = default;

void BayesianInferenceEngine::addNode(const BayesianNode& node) {
    network_[node.id] = node;
}

double BayesianInferenceEngine::calculatePosterior(
        const std::string& hypothesis,
        const std::string& evidence,
        double evidence_probability) {
    
    auto hyp_it = network_.find(hypothesis);
    if (hyp_it == network_.end()) {
        return 0.0;
    }

    double prior = hyp_it->second.prior_probability;
    
    // Get likelihood P(evidence|hypothesis)
    auto cond_it = hyp_it->second.conditional_probabilities.find(evidence);
    double likelihood = (cond_it != hyp_it->second.conditional_probabilities.end())
        ? cond_it->second
        : 0.5; // Default if not found

    // Calculate marginal P(evidence)
    double marginal = evidence_probability;
    if (marginal == 0.0) marginal = 0.5; // Default if not provided

    return bayesTheorem(likelihood, prior, marginal);
}

double BayesianInferenceEngine::calculateMarginal(const std::string& variable) {
    auto it = network_.find(variable);
    if (it == network_.end()) {
        return 0.5;
    }
    return it->second.prior_probability;
}

double BayesianInferenceEngine::inferWithEvidenceSet(
        const std::string& hypothesis,
        const std::vector<std::pair<std::string, bool>>& evidence_set) {
    
    auto hyp_it = network_.find(hypothesis);
    if (hyp_it == network_.end() || evidence_set.empty()) {
        return 0.5;
    }

    double posterior = hyp_it->second.prior_probability;

    for (const auto& evidence : evidence_set) {
        double likelihood = evidence.second ? 0.8 : 0.2; // Adjust based on evidence
        double marginal = 0.5; // Simplified
        posterior = bayesTheorem(likelihood, posterior, marginal);
    }

    return std::min(1.0, std::max(0.0, posterior));
}

double BayesianInferenceEngine::getThreatProbability(
        const std::string& threat,
        const std::vector<std::string>& vulnerabilities) {
    
    // Start with prior probability
    double threat_prob = calculateMarginal(threat);

    // Update with each vulnerability as evidence
    for (const auto& vuln : vulnerabilities) {
        double vuln_likelihood = 0.7; // P(vuln|threat)
        double marginal = 0.4; // P(vuln)
        threat_prob = bayesTheorem(vuln_likelihood, threat_prob, marginal);
    }

    return std::min(1.0, threat_prob);
}

double BayesianInferenceEngine::bayesTheorem(
        double likelihood,
        double prior,
        double marginal) {
    if (marginal == 0.0) {
        return likelihood * prior; // Fallback if marginal is zero
    }
    return (likelihood * prior) / marginal;
}

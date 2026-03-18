#include "threat_engine.h"
#include <algorithm>
#include <cmath>
#include <sstream>

ThreatEngine::ThreatEngine() = default;

ThreatEngine::~ThreatEngine() = default;

void ThreatEngine::addAsset(const Asset& asset) {
    assets_[asset.id] = asset;
}

double ThreatEngine::calculateBreachProbability(
        const std::string& asset_id,
        const std::vector<std::string>& vulnerabilities) {
    if (assets_.find(asset_id) == assets_.end()) {
        return 0.0;
    }

    if (vulnerabilities.empty()) {
        return 0.01; // 1% base probability with no vulnerabilities
    }

    // Calculate cumulative vulnerability score
    double cumulative_vuln_score = 0.0;
    for (const auto& vuln : vulnerabilities) {
        double cvss = estimateCVSSScore(vuln);
        cumulative_vuln_score += cvss;
    }

    // Normalize to probability (0-1)
    double base_probability = std::min(1.0, cumulative_vuln_score / 100.0);

    // Adjust for asset criticality
    double criticality = getAssetCriticality(asset_id);
    double breach_prob = base_probability * (1.0 + criticality * 0.5);

    return std::min(1.0, breach_prob);
}

double ThreatEngine::calculateRiskScore(
        const std::string& asset_id,
        double breach_probability,
        double impact,
        double exploitability) {
    // Risk = Probability × Impact × Exploitability
    double risk = breach_probability * impact * exploitability;
    return std::min(1.0, risk);
}

std::string ThreatEngine::generateNarrative(
        const std::string& asset_id,
        const std::vector<std::string>& threats) {
    std::stringstream narrative;

    auto asset_it = assets_.find(asset_id);
    std::string asset_name = (asset_it != assets_.end()) 
        ? asset_it->second.name 
        : asset_id;

    narrative << "Asset: " << asset_name << "\n";
    narrative << "Identified Threats:\n";

    for (size_t i = 0; i < threats.size(); ++i) {
        narrative << (i + 1) << ". " << threats[i] << "\n";
    }

    if (!threats.empty()) {
        double threat_count = threats.size();
        std::string severity = (threat_count > 3) ? "HIGH" : 
                              (threat_count > 1) ? "MEDIUM" : "LOW";
        narrative << "\nRisk Level: " << severity << "\n";
        narrative << "Recommended Actions:\n";

        if (threat_count > 3) {
            narrative << "- Implement network segmentation\n";
            narrative << "- Enable EDR solutions\n";
            narrative << "- Conduct penetration testing\n";
        } else if (threat_count > 1) {
            narrative << "- Review security policies\n";
            narrative << "- Apply latest patches\n";
        } else {
            narrative << "- Monitor asset closely\n";
            narrative << "- Maintain standard security baseline\n";
        }
    }

    return narrative.str();
}

std::string ThreatEngine::getThreatLevel(double risk_score) {
    if (risk_score >= 0.8) return "CRITICAL";
    if (risk_score >= 0.6) return "HIGH";
    if (risk_score >= 0.4) return "MEDIUM";
    if (risk_score >= 0.2) return "LOW";
    return "INFO";
}

std::vector<Asset> ThreatEngine::getAssets() const {
    std::vector<Asset> result;
    for (const auto& pair : assets_) {
        result.push_back(pair.second);
    }
    return result;
}

double ThreatEngine::estimateCVSSScore(const std::string& vuln_id) {
    // Estimate CVSS score based on vulnerability ID patterns
    // In production, this would query a real vulnerability database
    if (vuln_id.find("RCE") != std::string::npos) return 9.8;
    if (vuln_id.find("PRIV_ESC") != std::string::npos) return 8.8;
    if (vuln_id.find("XSS") != std::string::npos) return 6.1;
    if (vuln_id.find("SQLi") != std::string::npos) return 9.9;
    if (vuln_id.find("Auth") != std::string::npos) return 7.2;
    return 5.0; // Default medium severity
}

double ThreatEngine::getAssetCriticality(const std::string& asset_id) {
    auto it = assets_.find(asset_id);
    if (it != assets_.end()) {
        return it->second.criticality;
    }
    return 0.5; // Default criticality
}

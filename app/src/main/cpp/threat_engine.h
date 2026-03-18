#ifndef CYBER_DEFENSE_THREAT_ENGINE_H
#define CYBER_DEFENSE_THREAT_ENGINE_H

#include <string>
#include <vector>
#include <map>
#include <memory>

struct Asset {
    std::string id;
    std::string name;
    std::string type;
    double criticality;
    std::vector<std::string> vulnerabilities;
    std::vector<std::string> exposed_services;
};

struct AttackPath {
    std::vector<std::string> nodes;
    double probability;
    double risk_score;
    std::string description;
};

class ThreatEngine {
public:
    ThreatEngine();
    ~ThreatEngine();

    // Add asset to threat model
    void addAsset(const Asset& asset);

    // Calculate breach probability for an asset
    double calculateBreachProbability(const std::string& asset_id,
                                      const std::vector<std::string>& vulnerabilities);

    // Calculate risk score: P(breach) * Impact * Exploitability
    double calculateRiskScore(const std::string& asset_id,
                             double breach_probability,
                             double impact,
                             double exploitability);

    // Generate narrative describing threat
    std::string generateNarrative(const std::string& asset_id,
                                 const std::vector<std::string>& threats);

    // Get threat level (LOW, MEDIUM, HIGH, CRITICAL)
    std::string getThreatLevel(double risk_score);

    // Get all assets in the threat model
    std::vector<Asset> getAssets() const;

private:
    std::map<std::string, Asset> assets_;
    
    // Helper: Estimate CVSS score from vulnerability
    double estimateCVSSScore(const std::string& vuln_id);
    
    // Helper: Calculate asset criticality impact
    double getAssetCriticality(const std::string& asset_id);
};

#endif // CYBER_DEFENSE_THREAT_ENGINE_H

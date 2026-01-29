#pragma once

#include <string>
#include <vector>
#include <memory>

namespace medicore {

class Prescription;
class ConflictResult;

class Engine {
public:
    Engine();
    ~Engine();

    bool initialize();
    ConflictResult validatePrescription(const Prescription& prescription);
    void loadRules(const std::string& rulesPath);
    size_t getRuleCount() const;

private:
    class Impl;
    std::unique_ptr<Impl> pImpl;
};

} // namespace medicore

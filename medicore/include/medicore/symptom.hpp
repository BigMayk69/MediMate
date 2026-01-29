#pragma once

#include <string>
#include <vector>

namespace medicore {

class Symptom {
public:
    Symptom(const std::string& name, int severity);
    ~Symptom();

    std::string getName() const;
    int getSeverity() const;
    void setSeverity(int severity);
    bool isSevere() const; // Returns true if severity >= 7

private:
    std::string name;
    int severity; // 1-10 scale
};

} // namespace medicore

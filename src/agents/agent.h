#pragma once
#include "strategies/strategy.h"

class Agent : public Strategy {
public:
    virtual void learn(const State &current, int action, double reward, bool isTerminated,
                       const State &next) = 0;
    virtual void setTraining(bool on)     = 0;
    virtual void endEpisode()             = 0;
    virtual void load(const std::string &path, bool force = false) {}
    virtual void save(const std::string &path) const {}
};
#pragma once
#include "env/cartpole.h"
#include <string>

class EpisodeObserver {
public:
    virtual ~EpisodeObserver() = default;
    virtual void onEpisodeStart(int episode) {};
    virtual void onStep(const State &state, int episode, int step, const std::string &name) {};
    virtual void onEpisodeEnd(int episode, int reward) {};
};
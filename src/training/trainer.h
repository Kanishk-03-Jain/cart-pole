#pragma once
#include "agents/agent.h"
#include "evaluation/evaluator.h"
#include "evaluation/observer.h"

class Trainer {
    EpisodeObserver *observer;
    CartPole *env;

public:
    Trainer(CartPole *env, EpisodeObserver *observer = nullptr) {
        this->observer = observer;
        this->env  = env;
    }

    void train(Agent &agent, int episodes, int evalEvery = 0, int evaluateEpisodes = 0,
               int evalSeed = 42, std::string modelPath = "", bool pickBest = true) {
        Evaluator *validator = nullptr;
        if (evalEvery)
            validator = new Evaluator(evaluateEpisodes, evalSeed, this->observer);
        std::string name = agent.name();
        agent.setTraining(true);
        double best = -1;

        for (int episode = 1; episode <= episodes; episode++) {
            if (observer)
                observer->onEpisodeStart(episode);
            State      state = env->getState();
            StepResult res;
            int        step = 0;
            do {
                int action = agent.act(state);
                res        = env->step(action);
                agent.learn(state, action, res.reward, res.terminated, res.state);
                state = res.state;
                step++;
                if (observer)
                    observer->onStep(state, episode, step, name);
            } while (!res.terminated && !res.truncated);
            agent.endEpisode();
            if (observer)
                observer->onEpisodeEnd(episode, step);
            env->reset();

            if (evalEvery && episode % evalEvery == 0) {
                agent.setTraining(false);
                double ret = validator->evaluate(agent).meanReturn;
                std::cout << "episode: " << episode << " mean: " << ret
                          << ((ret > best) && (modelPath != "") ? " (saved)" : "") << std::endl;
                if (ret > best) {
                    best = ret;
                    if (modelPath != "") {
                        agent.save(modelPath);
                    }
                }
                agent.setTraining(true);
            }
        }
        agent.setTraining(false);
        if (modelPath != "" && pickBest) {
            agent.load(modelPath);
        }
        delete validator;
    }
};
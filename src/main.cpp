#include "agents/q_learning.h"
#include "evaluation/evaluator.h"
#include "renderer/renderer.h"
#include "strategies/lean.h"
#include "strategies/random.h"
#include "training/trainer.h"

int main() {
    CartPole env(420);
    Trainer          trainer(&env);
    QLearning        qLearningAgent(37);
    
    trainer.train(qLearningAgent, 5000, 1000, 10, 123, "models/q_learning.txt");
    
    // QLearning qLearningAgent(42);
    // qLearningAgent.load("models/q_learning.txt");
    EpisodeObserver *observer = new WindowObserver();
    Evaluator  evaluator(10, 42, observer);
    EvalReport rep = evaluator.evaluate(qLearningAgent);
    printReport(rep);

    delete observer;
    
    return 0;
}
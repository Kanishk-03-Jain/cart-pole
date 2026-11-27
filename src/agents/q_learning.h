#pragma once
#include "agent.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>

class QLearning : public Agent {
    double alpha      = 0.1;  // learning rate
    double gamma      = 0.99; // discount factor
    double epsilon    = 1.0;  // exploration factor
    double minEpsilon = 0.01;
    double decay      = 0.999;

    // dividing continuous values into bins so that we can index the table using state
    int                                    xBins     = 3;
    int                                    vxBins    = 3;
    int                                    thetaBins = 12;
    int                                    omegaBins = 12;
    std::vector<std::vector<double>>       qTable;
    std::mt19937                           rng;
    std::uniform_real_distribution<double> dist{0, 1};

    bool training = false;

    int bin(double val, double minVal, double maxVal, int bins) {
        int i = (int)((val - minVal) / (maxVal - minVal) * bins);
        return std::clamp(i, 0, bins - 1);
    }

    int hash(const State &state) {
        int h = bin(state.x, -X_THRESHOLD, X_THRESHOLD, xBins);
        h     = h * vxBins + bin(state.vx, -3.0, 3.0, vxBins);
        h     = h * thetaBins + bin(state.theta, -THETA_THRESHOLD, THETA_THRESHOLD, thetaBins);
        h     = h * omegaBins + bin(state.omega, -3.0, 3.0, omegaBins);

        return h;
    }

public:
    explicit QLearning(unsigned seed) {
        rng.seed(seed);

        int rows = xBins * vxBins * thetaBins * omegaBins;
        qTable.resize(rows, std::vector<double>(2, 0));
    }

    std::string name() const override { return "Q learning"; }

    int act(const State &state) override {
        if (training && dist(rng) < epsilon) {
            return dist(rng) > 0.5 ? 1 : 0;
        }
        return argMax(qTable.at(hash(state)));
    }

    void learn(const State &current, int action, double reward, bool isTerminated,
               const State &next) override {
        if (!isTerminated) {
            reward += gamma * max(qTable[hash(next)]);
        }
        qTable.at(hash(current)).at(action) +=
            alpha * (reward - qTable.at(hash(current)).at(action));
    }

    void save(const std::string &path) const override {
        std::filesystem::create_directories(std::filesystem::path(path).parent_path());
        std::ofstream out(path);
        out << xBins << " " << vxBins << " " << thetaBins << " " << omegaBins << "\n";
        out << std::setprecision(17);
        for (const auto &row : qTable) {
            out << row[0] << ' ' << row[1] << "\n";
        }
    }

    void load(const std::string &path, bool force = false) override {
        std::ifstream in(path);
        if (!in)
            throw std::runtime_error("no model at " + path);
        int nx, nv, nt, nw;
        in >> nx >> nv >> nt >> nw;
        if (nx != xBins || nv != vxBins || nt != thetaBins || nw != omegaBins) {
            if (force) {
                xBins     = nx;
                vxBins    = nv;
                thetaBins = nt;
                omegaBins = nw;
                int rows  = xBins * vxBins * thetaBins * omegaBins;
                qTable.resize(rows, std::vector<double>(2, 0));
            } else {
                throw std::runtime_error(path + " was trained on different bins, if you wish to "
                                                "use these bins, run load with force = true");
            }
        }
        for (auto &row : qTable)
            in >> row[0] >> row[1];
    }

    void setTraining(bool training) override { this->training = training; }

    void endEpisode() override {
        epsilon = std::max(minEpsilon, epsilon - 0.001);
        alpha   = std::max(0.01, alpha * decay);
    }

private:
    double max(const std::vector<double> &v) { return *max_element(v.begin(), v.end()); }

    int argMax(const std::vector<double> &v) { return max_element(v.begin(), v.end()) - v.begin(); }

    void print(std::vector<std::vector<double>> v) {
        for (auto &row : v) {
            for (double val : row) {
                std::cout << val << " ";
            }
            std::cout << std::endl;
        }
    }
};
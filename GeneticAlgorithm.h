#pragma once

#include "FlowShopProblem.h"
#include "Individual.h"

#include <random>
#include <string>
#include <vector>

class GeneticAlgorithm {
public:
    struct Parameters {
        int populationSize = 100;
        int maxGenerations = 500;
        double crossoverRate = 0.9;
        double mutationRate = 0.2;
        int tournamentSize = 2;
        int eliteCount = 1;
        unsigned int randomSeed = 42;
    };

    GeneticAlgorithm(const FlowShopProblem& problem, Parameters params);

    void run();

    const Individual& getBestIndividual() const;
    const std::vector<int>& getConvergenceBestOfGeneration() const;
    const std::vector<int>& getConvergenceBestSoFar() const;

    bool saveConvergenceLog(const std::string& filename) const;

private:
    const FlowShopProblem& problem_;
    Parameters params_;
    std::mt19937 rng_;

    std::vector<Individual> population_;
    Individual bestIndividual_;

    std::vector<int> convergenceBestOfGeneration_;
    std::vector<int> convergenceBestSoFar_;

private:
    void initializePopulation();
    void evaluateIndividual(Individual& individual) const;
    void evaluatePopulation(std::vector<Individual>& population) const;

    Individual tournamentSelection();

    Individual crossoverOX(const Individual& parent1, const Individual& parent2);
    void mutateSwap(Individual& individual);

    std::vector<Individual> createNextGeneration();

    static bool compareByMakespan(const Individual& a, const Individual& b);
};
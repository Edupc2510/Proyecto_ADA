#include "GeneticAlgorithm.h"
#include "Utils.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <unordered_set>

GeneticAlgorithm::GeneticAlgorithm(const FlowShopProblem& problem, Parameters params)
    : problem_(problem), params_(params), rng_(params.randomSeed) {
    if (problem_.getNumJobs() <= 0 || problem_.getNumMachines() <= 0) {
        throw std::invalid_argument("El problema no ha sido cargado correctamente.");
    }

    if (params_.populationSize <= 0) {
        throw std::invalid_argument("populationSize debe ser > 0.");
    }
    if (params_.maxGenerations <= 0) {
        throw std::invalid_argument("maxGenerations debe ser > 0.");
    }
    if (params_.tournamentSize <= 0) {
        throw std::invalid_argument("tournamentSize debe ser > 0.");
    }
    if (params_.eliteCount < 0 || params_.eliteCount > params_.populationSize) {
        throw std::invalid_argument("eliteCount inválido.");
    }
    if (params_.crossoverRate < 0.0 || params_.crossoverRate > 1.0) {
        throw std::invalid_argument("crossoverRate debe estar en [0,1].");
    }
    if (params_.mutationRate < 0.0 || params_.mutationRate > 1.0) {
        throw std::invalid_argument("mutationRate debe estar en [0,1].");
    }
}

bool GeneticAlgorithm::compareByMakespan(const Individual& a, const Individual& b) {
    return a.getMakespan() < b.getMakespan();
}

void GeneticAlgorithm::evaluateIndividual(Individual& individual) const {
    int makespan = problem_.computeMakespan(individual.getPermutation());
    individual.setMakespan(makespan);

    // Fitness auxiliar. La comparación real se hace por makespan.
    double fitness = 1.0 / (1.0 + static_cast<double>(makespan));
    individual.setFitness(fitness);
}

void GeneticAlgorithm::evaluatePopulation(std::vector<Individual>& population) const {
    for (auto& ind : population) {
        evaluateIndividual(ind);
    }
}

void GeneticAlgorithm::initializePopulation() {
    population_.clear();
    population_.reserve(params_.populationSize);

    const int numJobs = problem_.getNumJobs();
    std::vector<int> base(numJobs);
    std::iota(base.begin(), base.end(), 0);

    for (int i = 0; i < params_.populationSize; ++i) {
        std::vector<int> perm = base;
        std::shuffle(perm.begin(), perm.end(), rng_);
        population_.emplace_back(perm);
    }

    evaluatePopulation(population_);

    auto bestIt = std::min_element(population_.begin(), population_.end(), compareByMakespan);
    bestIndividual_ = *bestIt;
}

Individual GeneticAlgorithm::tournamentSelection() {
    std::uniform_int_distribution<int> dist(0, static_cast<int>(population_.size()) - 1);

    Individual best = population_[dist(rng_)];
    for (int i = 1; i < params_.tournamentSize; ++i) {
        const Individual& challenger = population_[dist(rng_)];
        if (challenger.getMakespan() < best.getMakespan()) {
            best = challenger;
        }
    }
    return best;
}

Individual GeneticAlgorithm::crossoverOX(const Individual& parent1, const Individual& parent2) {
    const std::vector<int>& p1 = parent1.getPermutation();
    const std::vector<int>& p2 = parent2.getPermutation();
    const int n = static_cast<int>(p1.size());

    std::uniform_int_distribution<int> cutDist(0, n - 1);
    int left = cutDist(rng_);
    int right = cutDist(rng_);
    if (left > right) {
        std::swap(left, right);
    }

    std::vector<int> child(n, -1);
    std::vector<bool> used(n, false);

    // 1) Copiar segmento del padre 1
    for (int i = left; i <= right; ++i) {
        child[i] = p1[i];
        used[p1[i]] = true;
    }

    // 2) Completar con el orden relativo del padre 2, empezando desde right+1
    int childPos = (right + 1) % n;

    for (int offset = 0; offset < n; ++offset) {
        int idx = (right + 1 + offset) % n;
        int gene = p2[idx];

        if (!used[gene]) {
            child[childPos] = gene;
            used[gene] = true;
            childPos = (childPos + 1) % n;
        }
    }

    return Individual(child);
}

void GeneticAlgorithm::mutateSwap(Individual& individual) {
    std::vector<int>& perm = individual.getPermutation();
    const int n = static_cast<int>(perm.size());
    if (n < 2) {
        return;
    }

    std::uniform_int_distribution<int> dist(0, n - 1);
    int i = dist(rng_);
    int j = dist(rng_);
    while (j == i) {
        j = dist(rng_);
    }

    std::swap(perm[i], perm[j]);
}

std::vector<Individual> GeneticAlgorithm::createNextGeneration() {
    std::vector<Individual> nextPopulation;
    nextPopulation.reserve(params_.populationSize);

    // Ordenar población actual para aplicar elitismo
    std::vector<Individual> sortedPopulation = population_;
    std::sort(sortedPopulation.begin(), sortedPopulation.end(), compareByMakespan);

    // 1) Copiar élite
    for (int i = 0; i < params_.eliteCount; ++i) {
        nextPopulation.push_back(sortedPopulation[i]);
    }

    std::uniform_real_distribution<double> probDist(0.0, 1.0);

    // 2) Generar el resto
    while (static_cast<int>(nextPopulation.size()) < params_.populationSize) {
        Individual parent1 = tournamentSelection();
        Individual parent2 = tournamentSelection();

        Individual child1 = parent1;
        Individual child2 = parent2;

        if (probDist(rng_) < params_.crossoverRate) {
            child1 = crossoverOX(parent1, parent2);
            child2 = crossoverOX(parent2, parent1);
        }

        if (probDist(rng_) < params_.mutationRate) {
            mutateSwap(child1);
        }
        if (probDist(rng_) < params_.mutationRate) {
            mutateSwap(child2);
        }

        evaluateIndividual(child1);
        nextPopulation.push_back(child1);

        if (static_cast<int>(nextPopulation.size()) < params_.populationSize) {
            evaluateIndividual(child2);
            nextPopulation.push_back(child2);
        }
    }

    return nextPopulation;
}

void GeneticAlgorithm::run() {
    initializePopulation();

    convergenceBestOfGeneration_.clear();
    convergenceBestSoFar_.clear();

    // Generación 0 = población inicial
    {
        auto bestIt = std::min_element(population_.begin(), population_.end(), compareByMakespan);
        int bestGen = bestIt->getMakespan();

        if (bestGen < bestIndividual_.getMakespan()) {
            bestIndividual_ = *bestIt;
        }

        convergenceBestOfGeneration_.push_back(bestGen);
        convergenceBestSoFar_.push_back(bestIndividual_.getMakespan());
    }

    for (int generation = 1; generation <= params_.maxGenerations; ++generation) {
        population_ = createNextGeneration();

        auto bestIt = std::min_element(population_.begin(), population_.end(), compareByMakespan);
        int bestGen = bestIt->getMakespan();

        if (bestGen < bestIndividual_.getMakespan()) {
            bestIndividual_ = *bestIt;
        }

        convergenceBestOfGeneration_.push_back(bestGen);
        convergenceBestSoFar_.push_back(bestIndividual_.getMakespan());
    }
}

const Individual& GeneticAlgorithm::getBestIndividual() const {
    return bestIndividual_;
}

const std::vector<int>& GeneticAlgorithm::getConvergenceBestOfGeneration() const {
    return convergenceBestOfGeneration_;
}

const std::vector<int>& GeneticAlgorithm::getConvergenceBestSoFar() const {
    return convergenceBestSoFar_;
}

bool GeneticAlgorithm::saveConvergenceLog(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out.is_open()) {
        std::cerr << "Error: no se pudo abrir " << filename << " para escritura.\n";
        return false;
    }

    out << "Generation BestOfGeneration BestSoFar\n";
    for (size_t i = 0; i < convergenceBestOfGeneration_.size(); ++i) {
        out << i << ' '
            << convergenceBestOfGeneration_[i] << ' '
            << convergenceBestSoFar_[i] << '\n';
    }

    return true;
}
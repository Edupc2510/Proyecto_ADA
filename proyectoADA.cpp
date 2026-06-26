#include "FlowShopProblem.h"
#include "GeneticAlgorithm.h"
#include "Utils.h"

#include <chrono>
#include <exception>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Uso: " << argv[0] << " <instancia.txt>\n";
        return 1;
    }

    const std::string instanceFile = argv[1];

    FlowShopProblem problem;
    if (!problem.loadFromFile(instanceFile)) {
        std::cerr << "No se pudo cargar la instancia.\n";
        return 1;
    }

    // ==========================
    // Parámetros configurables
    // ==========================
    GeneticAlgorithm::Parameters params;
    params.populationSize = 100;
    params.maxGenerations = 500;
    params.crossoverRate = 0.90;
    params.mutationRate = 0.20;
    params.tournamentSize = 2;
    params.eliteCount = 1;
    params.randomSeed = 42; // reproducible

    try {
        GeneticAlgorithm ga(problem, params);

        auto startTime = std::chrono::high_resolution_clock::now();
        ga.run();
        auto endTime = std::chrono::high_resolution_clock::now();

        std::chrono::duration<double> elapsed = endTime - startTime;

        const Individual& best = ga.getBestIndividual();

        std::cout << "==============================\n";
        std::cout << "PFSP solved with Genetic Algorithm\n";
        std::cout << "==============================\n";
        std::cout << "Jobs: " << problem.getNumJobs() << '\n';
        std::cout << "Machines: " << problem.getNumMachines() << '\n';
        std::cout << "Best sequence: " << Utils::permutationToString(best.getPermutation()) << '\n';
        std::cout << "Best makespan: " << best.getMakespan() << '\n';
        std::cout << "Execution time (s): " << elapsed.count() << '\n';

        if (!ga.saveConvergenceLog("logs_convergencia.txt")) {
            std::cerr << "Advertencia: no se pudo guardar logs_convergencia.txt\n";
        }

        if (!problem.exportGanttData("gantt_data.txt", best.getPermutation())) {
            std::cerr << "Advertencia: no se pudo guardar gantt_data.txt\n";
        }

        return 0;
    }
    catch (const std::exception& e) {
        std::cerr << "Error durante la ejecución: " << e.what() << '\n';
        return 1;
    }
}
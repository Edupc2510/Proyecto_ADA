#pragma once

#include <string>
#include <vector>

class FlowShopProblem {
public:
    struct ScheduleResult {
        int makespan = 0;
        // startTimes[pos][machine]
        std::vector<std::vector<int>> startTimes;
        // finishTimes[pos][machine]
        std::vector<std::vector<int>> finishTimes;
    };

    FlowShopProblem() = default;

    bool loadFromFile(const std::string& filename);

    int getNumJobs() const;
    int getNumMachines() const;
    const std::vector<std::vector<int>>& getProcessingTimes() const;

    // Evalúa una permutación y devuelve solo el makespan
    int computeMakespan(const std::vector<int>& permutation) const;

    // Evalúa una permutación y devuelve toda la tabla de tiempos
    ScheduleResult evaluatePermutation(const std::vector<int>& permutation) const;

    // Exporta los datos para el diagrama de Gantt usando la mejor permutación
    bool exportGanttData(const std::string& filename,
                         const std::vector<int>& permutation) const;

private:
    int numJobs_ = 0;
    int numMachines_ = 0;

    // processingTimes_[job][machine]
    std::vector<std::vector<int>> processingTimes_;

    bool isValidPermutation(const std::vector<int>& permutation) const;
};
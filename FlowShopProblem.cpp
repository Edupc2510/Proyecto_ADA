#include "FlowShopProblem.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <limits>
#include <string>
#include <vector>

bool FlowShopProblem::loadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        std::cerr << "Error: no se pudo abrir el archivo de instancia: "
            << filename << '\n';
        return false;
    }

    numJobs_ = 0;
    numMachines_ = 0;
    processingTimes_.clear();

    // Leer la primera línea
    std::string firstLine;
    if (!std::getline(in, firstLine)) {
        std::cerr << "Error: el archivo está vacío.\n";
        return false;
    }

    // Intentar interpretar la primera línea como "numJobs numMachines"
    {
        std::istringstream iss(firstLine);
        if (!(iss >> numJobs_ >> numMachines_)) {
            // No eran dos enteros: entonces asumimos que es línea descriptiva
            if (!(in >> numJobs_ >> numMachines_)) {
                std::cerr << "Error: no se pudo leer numJobs y numMachines.\n";
                return false;
            }
            // Consumir el fin de línea pendiente después de leer con >>
            in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        // Si sí eran dos enteros, ya quedó leído el encabezado y seguimos
    }

    if (numJobs_ <= 0 || numMachines_ <= 0) {
        std::cerr << "Error: numJobs o numMachines inválidos.\n";
        return false;
    }

    processingTimes_.assign(numJobs_, std::vector<int>(numMachines_, 0));

    // Leer una línea por job con pares (machine processing_time)
    for (int job = 0; job < numJobs_; ++job) {
        std::string line;

        // Saltar líneas vacías si existieran
        do {
            if (!std::getline(in, line)) {
                std::cerr << "Error: faltan líneas de trabajos en la instancia.\n";
                return false;
            }
        } while (line.empty());

        std::istringstream iss(line);
        std::vector<bool> machineSeen(numMachines_, false);

        for (int k = 0; k < numMachines_; ++k) {
            int machine = -1;
            int time = -1;

            if (!(iss >> machine >> time)) {
                std::cerr << "Error: formato inválido en la línea del trabajo "
                    << job << ". Se esperaban "
                    << numMachines_ << " pares (machine time).\n";
                return false;
            }

            if (machine < 0 || machine >= numMachines_) {
                std::cerr << "Error: índice de máquina fuera de rango en job "
                    << job << ": " << machine << '\n';
                return false;
            }

            if (machineSeen[machine]) {
                std::cerr << "Error: máquina repetida en job "
                    << job << ": " << machine << '\n';
                return false;
            }

            if (time < 0) {
                std::cerr << "Error: tiempo de procesamiento negativo en job "
                    << job << ", machine " << machine << '\n';
                return false;
            }

            processingTimes_[job][machine] = time;
            machineSeen[machine] = true;
        }

        // Verificar que estén todas las máquinas
        for (int m = 0; m < numMachines_; ++m) {
            if (!machineSeen[m]) {
                std::cerr << "Error: falta la máquina " << m
                    << " en la definición del job " << job << '\n';
                return false;
            }
        }
    }

    return true;
}

int FlowShopProblem::getNumJobs() const {
    return numJobs_;
}

int FlowShopProblem::getNumMachines() const {
    return numMachines_;
}

const std::vector<std::vector<int>>& FlowShopProblem::getProcessingTimes() const {
    return processingTimes_;
}

bool FlowShopProblem::isValidPermutation(const std::vector<int>& permutation) const {
    if (static_cast<int>(permutation.size()) != numJobs_) {
        return false;
    }

    std::vector<bool> seen(numJobs_, false);
    for (int job : permutation) {
        if (job < 0 || job >= numJobs_) {
            return false;
        }
        if (seen[job]) {
            return false;
        }
        seen[job] = true;
    }

    return true;
}

int FlowShopProblem::computeMakespan(const std::vector<int>& permutation) const {
    return evaluatePermutation(permutation).makespan;
}

FlowShopProblem::ScheduleResult
FlowShopProblem::evaluatePermutation(const std::vector<int>& permutation) const {
    if (!isValidPermutation(permutation)) {
        throw std::invalid_argument("Permutación inválida en evaluatePermutation().");
    }

    ScheduleResult result;
    result.startTimes.assign(numJobs_, std::vector<int>(numMachines_, 0));
    result.finishTimes.assign(numJobs_, std::vector<int>(numMachines_, 0));

    // pos = posición en la secuencia; job = ID real del trabajo
    for (int pos = 0; pos < numJobs_; ++pos) {
        int job = permutation[pos];

        for (int machine = 0; machine < numMachines_; ++machine) {
            int machineAvailable = (pos > 0) ? result.finishTimes[pos - 1][machine] : 0;
            int jobAvailable = (machine > 0) ? result.finishTimes[pos][machine - 1] : 0;

            int start = std::max(machineAvailable, jobAvailable);
            int finish = start + processingTimes_[job][machine];

            result.startTimes[pos][machine] = start;
            result.finishTimes[pos][machine] = finish;
        }
    }

    result.makespan = result.finishTimes[numJobs_ - 1][numMachines_ - 1];
    return result;
}

bool FlowShopProblem::exportGanttData(const std::string& filename,
    const std::vector<int>& permutation) const {
    try {
        ScheduleResult schedule = evaluatePermutation(permutation);

        std::ofstream out(filename);
        if (!out.is_open()) {
            std::cerr << "Error: no se pudo abrir " << filename
                << " para escribir datos de Gantt.\n";
            return false;
        }

        // Formato: job machine start finish
        // job = ID real del trabajo
        for (int pos = 0; pos < numJobs_; ++pos) {
            int job = permutation[pos];
            for (int machine = 0; machine < numMachines_; ++machine) {
                out << job << ' '
                    << machine << ' '
                    << schedule.startTimes[pos][machine] << ' '
                    << schedule.finishTimes[pos][machine] << '\n';
            }
        }

        return true;
    }
    catch (const std::exception& e) {
        std::cerr << "Error exportando Gantt: " << e.what() << '\n';
        return false;
    }
}
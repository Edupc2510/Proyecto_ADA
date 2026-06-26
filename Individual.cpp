#include "Individual.h"

Individual::Individual(std::vector<int> permutation)
    : permutation_(std::move(permutation)) {}

const std::vector<int>& Individual::getPermutation() const {
    return permutation_;
}

std::vector<int>& Individual::getPermutation() {
    return permutation_;
}

int Individual::getMakespan() const {
    return makespan_;
}

void Individual::setMakespan(int makespan) {
    makespan_ = makespan;
}

double Individual::getFitness() const {
    return fitness_;
}

void Individual::setFitness(double fitness) {
    fitness_ = fitness;
}

bool Individual::operator<(const Individual& other) const {
    return makespan_ < other.makespan_;
}

bool Individual::operator>(const Individual& other) const {
    return makespan_ > other.makespan_;
}
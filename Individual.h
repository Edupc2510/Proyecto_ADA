#pragma once

#include <vector>

class Individual {
public:
    Individual() = default;
    explicit Individual(std::vector<int> permutation);

    const std::vector<int>& getPermutation() const;
    std::vector<int>& getPermutation();

    int getMakespan() const;
    void setMakespan(int makespan);

    double getFitness() const;
    void setFitness(double fitness);

    bool operator<(const Individual& other) const;
    bool operator>(const Individual& other) const;

private:
    std::vector<int> permutation_;
    int makespan_ = 0;
    double fitness_ = 0.0;
};
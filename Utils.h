#pragma once

#include <string>
#include <vector>

namespace Utils {

std::string permutationToString(const std::vector<int>& permutation);

bool isValidPermutation(const std::vector<int>& permutation, int numJobs);

} // namespace Utils
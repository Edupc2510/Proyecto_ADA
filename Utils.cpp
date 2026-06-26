#include "Utils.h"

#include <sstream>
#include <vector>

namespace Utils {

    std::string permutationToString(const std::vector<int>& permutation) {
        std::ostringstream oss;
        for (size_t i = 0; i < permutation.size(); ++i) {
            oss << permutation[i];
            if (i + 1 < permutation.size()) {
                oss << ' ';
            }
        }
        return oss.str();
    }

    bool isValidPermutation(const std::vector<int>& permutation, int numJobs) {
        if (static_cast<int>(permutation.size()) != numJobs) {
            return false;
        }

        std::vector<bool> seen(numJobs, false);
        for (int job : permutation) {
            if (job < 0 || job >= numJobs || seen[job]) {
                return false;
            }
            seen[job] = true;
        }

        return true;
    }

} // namespace Utils
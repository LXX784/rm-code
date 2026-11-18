#ifndef MEAN_LENGTH_H
#define MEAN_LENGTH_H

#include <vector>
#include <optional>

std::optional<double> meanLength(const std::vector<double>& lengths);
int countGreaterEqual(const std::vector<double>& lengths,double threshold);
#endif

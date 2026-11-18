#include "mean_length.h"

std::optional<double> meanLength(const std::vector<double>& lengths)
{
if(lengths.empty())
{
return std::nullopt;
}
double sum=0.0;
for(double num : lengths)
{
sum+=num;
}
return sum/lengths.size();
}

int countGreaterEqual(const std::vector<double>& lengths,double threshold)
{
int count=0;
for(double num : lengths)
{
if(num>=threshold)
{
count++;
}
}
return count;
}

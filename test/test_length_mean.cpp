#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>
#include "mean_length.h"
int main()
{
std::vector<double> a={1.0,2.0,3.0,4.0,5.0};
auto ma=meanLength(a);
assert(ma.has_value());
assert(std::abs(ma.value()-3.0)<1e-9);
std::vector<double> b={2.0,4.0,6.0};
auto mb=meanLength(b);
assert(mb.has_value());
assert(std::abs(mb.value()-4.0)<1e-9);
std::vector<double> empty={};
auto me=meanLength(empty);
assert(!me.has_value());
assert(countGreaterEqual(a,3.0)==3);
assert(countGreaterEqual(b,4.0)==2);
assert(countGreaterEqual(empty,0.0)==0);
std::cout<<"ALL tests passed."<<std::endl;
return 0;
}

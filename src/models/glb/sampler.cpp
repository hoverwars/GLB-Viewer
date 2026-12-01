#include "sampler.h"

#include <stdexcept>
#include <format>

using namespace std;

int Sampler::DEFAULT_WRAP_S = 10497;
int Sampler::DEFAULT_WRAP_T = 10497;

Sampler::Sampler(string name, int magFilter, int minFilter, int wrapS, int wrapT)
{
    if (magFilter != -1 && magFilter != 9728 && magFilter != 9729)
        throw runtime_error(format("Invalid magFilter value. Allowed: -1, 9728, 9729. Provided: {}", magFilter));

    if (minFilter != -1 && minFilter != 9728 && minFilter != 9729 && minFilter != 9984 && minFilter != 9985 && minFilter != 9986 && minFilter != 9987)
        throw runtime_error(format("Invalid minFilter value. Allowed: -1, 9728, 9729, 9984, 9985, 9986, 9987. Provided: {}", minFilter));

    if (wrapS != 33071 && wrapS != 33648 && wrapS != 10497)
        throw runtime_error(format("Invalid wrapS value. Allowed: 33071, 33648, 10497. Provided: {}", wrapS));

    if (wrapT != 33071 && wrapT != 33648 && wrapT != 10497)
        throw runtime_error(format("Invalid wrapT value. Allowed: 33071, 33648, 10497. Provided: {}", wrapT));

    _name = name;
    _magFilter = magFilter;
    _minFilter = minFilter;
    _wrapS = wrapS;
    _wrapT = wrapT;
}
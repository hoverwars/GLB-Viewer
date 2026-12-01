#ifndef SAMPLER_H
#define SAMPLER_H

#include <string>

using namespace std;

class Sampler
{
private:
    string _name;
    int _magFilter;
    int _minFilter;
    int _wrapS;
    int _wrapT;

public:
    static int DEFAULT_WRAP_S;
    static int DEFAULT_WRAP_T;

    Sampler(string name, int magFilter, int minFilter, int wrapS, int wrapT);
};

#endif
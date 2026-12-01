#ifndef TEXTURE_H
#define TEXTURE_H

#include "image.h"
#include "sampler.h"

using namespace std;

class Texture
{
private:
    Image* _source;
    string _name;
    Sampler* _sampler;

public:
    Texture(string name, Sampler* sampler, Image* source);
};

#endif
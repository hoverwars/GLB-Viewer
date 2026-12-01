#include "texture.h"

using namespace std;

Texture::Texture(string name, Sampler* sampler, Image* source)
{
    _name = name;
    _sampler = sampler;
    _source = source;
}

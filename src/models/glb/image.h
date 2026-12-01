#ifndef IMAGE_H
#define IMAGE_H

#include <string>

#include "buffer/bufferViewImplementations.h"

using namespace std;

class Image
{
private:
    bool _localImage;
    string _name;
    string _mimeType;
    ByteBufferView* _buffer;

public:
    Image(string name, string mimeType, ByteBufferView* buffer);
};

#endif
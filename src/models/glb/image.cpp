#include "image.h"

#include <stdexcept>

using namespace std;

Image::Image(string name, string mimeType, ByteBufferView* buffer)
{
    if (buffer == nullptr)
    {
        throw runtime_error("Cannot instanciate local image with missing buffer");
    }

    _localImage = true;
    _name = name;
    _mimeType = mimeType;
    _buffer = buffer;
}
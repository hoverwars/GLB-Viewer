#ifndef BUFFER_VIEW_IMPLEMENTATIONS_H
#define BUFFER_VIEW_IMPLEMENTATIONS_H

#include <glm/glm.hpp>

#include "bufferView.h"

template <typename T>
class ScalarBufferView : public BufferView<T, T>
{
private:
    virtual T buildContainer(T values[], unsigned __int8 length);

public:
    ScalarBufferView(unsigned char* bytes, unsigned long length);
};

template <typename T>
class Vector3dBufferView : public BufferView<glm::vec3, T>
{
private:
    virtual glm::vec3 buildContainer(T values[], unsigned __int8 length);

public:
    Vector3dBufferView(unsigned char* bytes, unsigned long length);
};

template <typename T>
class Vector2dBufferView : public BufferView<glm::vec2, T>
{
private:
    virtual glm::vec2 buildContainer(T values[], unsigned __int8 length);

public:
    Vector2dBufferView(unsigned char* bytes, unsigned long length);
};

class ByteBufferView : public BufferView<byte, byte>
{
private:
    virtual byte buildContainer(byte values[], unsigned __int8 length);

public:
    ByteBufferView(unsigned char* bytes, unsigned long length);
};

#endif
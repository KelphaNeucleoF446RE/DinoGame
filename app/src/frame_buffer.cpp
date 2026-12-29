#include "frame_buffer.h"

using namespace kelpha_games;

void FrameBuffer::clear()
{
    buf_.fill(0x00);
}

void FrameBuffer::setPixel(int16_t x, int16_t y, bool on)
{
    if ((x < 0) || (x >= WIDTH) || (y < 0) || (y >= HEIGHT)) { return; }

    size_t index = x + ((y / 8) * WIDTH);
    uint8_t bit  = 1U << (y % 8);
    if (on) { buf_[index] |=  bit; }
    else    { buf_[index] &= ~bit; }
}

// Draws a sprint stroted in raw-major formate ( 1 byte per raw for <= 8px wid or 2 byte for <= 16px)
void FrameBuffer::drawSprite16(int16_t x, int16_t y, const uint16_t *sprint, uint8_t h)
{
    for (uint8_t row = 0; row < h; ++row)
    {
        uint16_t rowBits = sprint[row];
        for (uint8_t col = 0; col < 16; ++col)
        {
            if (rowBits & (0x8000U >> col))
            {
                setPixel((x + col), (y + row), true);
            }
        }
    }
}

void FrameBuffer::drawHLine(int16_t x, int16_t y, uint8_t len)
{
    for (uint8_t i = 0; i < len; ++i)
    {
        setPixel((x + i), y, true);
    }
}

const uint8_t* FrameBuffer::data() const
{
    return buf_.data();
}


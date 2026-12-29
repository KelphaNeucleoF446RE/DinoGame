#ifndef INC_FRAME_BUFFER_H
#define INC_FRAME_BUFFER_H

#include <array>
#include <cstdint>
#include <cstdlib>

namespace kelpha_games
{
    
    // 128X64 monochrome framebuffer (8 pages X 128 columns = 1024 bytes)
    class FrameBuffer
    {
    public:
        static constexpr uint8_t WIDTH = 128;
        static constexpr uint8_t HEIGHT = 64;
        static constexpr size_t SIZE = (WIDTH * HEIGHT) / 8;

        void clear();
        void setPixel(int16_t x, int16_t y, bool on = true);
        void drawSprite16(int16_t x, int16_t y, const uint16_t *sprint, uint8_t h);
        void drawHLine(int16_t x, int16_t y, uint8_t len);
            
        const uint8_t *data() const;

    private:
        std::array<uint8_t, SIZE> buf_{};
    };
}

#endif // INC_FRAME_BUFFER_H

#ifndef INC__DINO_H
#define INC__DINO_H

#include <cstdint>
#include "frame_buffer.h"

namespace kelpha_games
{
    class DinoGame
    {
    public:
        static constexpr uint16_t GROUND_Y  = 56;
        static constexpr uint16_t DINO_X    = 14;
        static constexpr uint16_t DINO_SIZE = 16;

        // Simple 16x16 Dino Sprite (MSB = leftmost pixel)
        static const uint16_t DINO_SPRITE[16];

        // Simple 8x16 Cactus Sprite (aligned to upper byte of uint16_t)
        static const uint16_t CACTUS_SPRITE[16];

        void reset();
        void onJumpPressed();
        void update();
        void render(FrameBuffer &fb) const;

    private:
        float dinoY_ = GROUND_Y - DINO_SIZE;
        float velY_ = 0.0f;
        int16_t cactusX_ = 128;
        int16_t speed_ = 3;
        uint32_t score_ = 0;
        bool gameOver_ = false;
    };
}
#endif // INC__DINO_H
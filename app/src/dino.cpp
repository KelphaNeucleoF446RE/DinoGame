#include "dino.h"


using namespace kelpha_games;


// Simple 16x16 Dino Sprite (MSB = leftmost pixel)
const uint16_t DinoGame::DINO_SPRITE[16] = {
    0x07E0, 0x0FF0, 0x0DF0, 0x0FF0,
    0x0FC0, 0x0FE0, 0x8FC0, 0xDFC0,
    0xFFF0, 0x7FE0, 0x3FC0, 0x1F80,
    0x1B00, 0x1100, 0x1100, 0x1980
};

// Simple 8x16 Cactus Sprite (aligned to upper byte of uint16_t)
const uint16_t DinoGame::CACTUS_SPRITE[16] = {
    0x1800, 0x1800, 0x5800, 0x5A00,
    0x5A00, 0x7A00, 0x3E00, 0x1C00,
    0x1800, 0x1800, 0x1800, 0x1800,
    0x1800, 0x1800, 0x1800, 0x1800
};

void DinoGame::reset()
{
    dinoY_ = GROUND_Y - DINO_SIZE;
    velY_ = 0.0f;
    cactusX_ = 128;
    speed_ = 3;
    score_ = 0;
    gameOver_ = false;
}

void DinoGame::onJumpPressed() {
    if (gameOver_) {
        reset();
        return;
    }
    if (dinoY_ >= (GROUND_Y - DINO_SIZE)) {
        velY_ = -6.5f;
    }
}

void DinoGame::update() {
    if (gameOver_) return;

    // 1. Dino vertical physics
    dinoY_ += velY_;
    velY_ += 0.65f; // Gravity
    if (dinoY_ >= (GROUND_Y - DINO_SIZE)) {
        dinoY_ = GROUND_Y - DINO_SIZE;
        velY_ = 0.0f;
    }

    // 2. Move cactus & respawn
    cactusX_ -= speed_;
    if (cactusX_ < -10) {
        cactusX_ = 128 + (std::rand() % 40);
        score_++;
        // Gradually increase speed every 5 points
        if (score_ % 5 == 0 && speed_ < 7) {
            speed_++;
        }
    }

    // 3. Forgiving AABB Collision Detection
    int16_t dY = static_cast<int16_t>(dinoY_);
    bool xOverlap = (DINO_X + 3 < cactusX_ + 6) && (DINO_X + 12 > cactusX_ + 1);
    bool yOverlap = (dY + 2 < GROUND_Y) && (dY + 14 > GROUND_Y - 14);
    if (xOverlap && yOverlap) {
        gameOver_ = true;
    }
}

void DinoGame::render(FrameBuffer& fb) const {
    fb.clear();
    fb.drawHLine(0, GROUND_Y, 128);
    fb.drawSprite16(DINO_X, static_cast<int16_t>(dinoY_), DINO_SPRITE, 16);
    fb.drawSprite16(cactusX_, GROUND_Y - 16, CACTUS_SPRITE, 16);
    // Optional: Render score_ or "GAME OVER" text using your gLCD font routine
}



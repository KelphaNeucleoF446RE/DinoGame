#include "system.h"


#include "display_driver/ks0108.h"
#include "display_driver/glcd.h"
#include "display_driver/fonts/font_5x8.h"

#include "dino.h"
#include "keypad.h"

using namespace kelpha_games;



int main(void)
{
    system_setup();
    
    ks0108_init();
    glcd_set_font(&font_5x8, GLCD_OVERWRITE);

    keypad_init();
    
    DinoGame dinoGame;
    FrameBuffer framebuffer;
    

    glcd_clear();
    glcd_goto(25, 28);
    glcd_print_string("PE3 TO START");
    glcd_render();

    while (!keypad_take_jump()) {
        delay_ms(10);
    }

    while (1)
    {
        
        if (keypad_take_jump())
        {
            dinoGame.onJumpPressed();
        }

        dinoGame.update();
        dinoGame.render(framebuffer);
        glcd_clear();
        glcd_draw_bitmap(
            0, 0, FrameBuffer::WIDTH, FrameBuffer::HEIGHT,
            framebuffer.data(), GLCD_BLACK
        );
        glcd_render();
        delay_ms(30);
    }

    return 0;
}
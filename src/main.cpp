#include "cube.h"
#include "protocol_handler.h"
#include "effects.h"

int main(){

    Cube cubo;
    Protocol_handler prot;
    int res = prot.open();

    if(res != 0){
        return 0;
    }
    Effects efeito(&prot, &cubo);
    uint8_t c = 0;

    while(1){

        prot.clear_cube();
        cubo.set_leds(c);

        for(int i = 0; i < 120; i++){
             efeito.sleep_for(50);
             efeito.meteors();

             prot.send_cube(i % 10, cubo.get_leds());
             prot.activate_cube(i % 10);
        }

        prot.clear_cube();
        cubo.set_leds(c);

        efeito.cross_fill_up();

        prot.clear_cube();
        cubo.set_leds(c);

       for(int i = 0; i < 120; i++){
            efeito.sleep_for(25);
            efeito.random_leds();

            prot.send_cube(i % 10, cubo.get_leds());
            prot.activate_cube(i % 10);
        }

        prot.clear_cube();
        cubo.set_leds(c);

        efeito.fill_with_planes();

        prot.clear_cube();
        cubo.set_leds(c);
    }

    return 0;

}

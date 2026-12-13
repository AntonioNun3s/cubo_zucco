#include "cube.h"
#include "protocol_handler.h"
#include "effect.h"

// usage: cubo_zucco.exe [serial port]   (default: COM8)

int main(int argc, char *argv[]){

    Cube cubo;
    Protocol_handler prot(argc > 1 ? argv[1] : "COM8");
    int res = prot.open();

    if(res != 0){
        return 1;
    }
    Effects efeito(&prot, &cubo);

    while(1){

        prot.clear_cube();
        cubo.clear_leds();

        for(int i = 0; i < 120; i++){
             efeito.sleep_for(50);
             efeito.meteors();

             prot.send_cube(i % 10, cubo.get_leds());
             prot.activate_cube(i % 10);
        }

        prot.clear_cube();
        cubo.clear_leds();

        efeito.cross_fill_up();

        prot.clear_cube();
        cubo.clear_leds();

       for(int i = 0; i < 120; i++){
            efeito.sleep_for(25);
            efeito.random_leds();

            prot.send_cube(i % 10, cubo.get_leds());
            prot.activate_cube(i % 10);
        }

        prot.clear_cube();
        cubo.clear_leds();

        efeito.fill_with_planes();

        prot.clear_cube();
        cubo.clear_leds();
    }

    return 0;

}

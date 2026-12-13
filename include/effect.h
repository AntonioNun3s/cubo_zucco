#ifndef EFFECTS_H_
#define EFFECTS_H_
#include <protocol_handler.h>
#include <cube.h>

#include <random>
#include <chrono>
#include <thread>

class Effects{

public:
    Effects(Protocol_handler *new_prot, Cube* new_cube);
    virtual ~Effects();

    void meteors();
    void cross_fill_up();
    void random_leds();
    void fill_with_planes();
    void sleep_for(int ms);

private:
    Protocol_handler *prot;
    uint8_t (*cube_ptr)[8][8][8];
    Cube *cubo;
};

#endif
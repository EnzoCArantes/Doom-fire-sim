#ifndef FIRE_MANAGER_HPP
#define FIRE_MANAGER_HPP

#include <SDL3/SDL.h>
#include <iostream>

class Fogo{
private:

uint32_t * paleta;
uint8_t * fogo;

int WIDTH, HEIGHT;
uint8_t paleta_size, spread_chance;

public:
    Fogo();
    Fogo(int Width, int Height, uint32_t* paleta, uint8_t paleta_size, uint8_t spread_chance);

    ~Fogo();

    void set_paleta(uint32_t* paleta, uint8_t paleta_size);

    bool set_temp(int x, int y, uint8_t temp);
    void clear_temp();
    void clear_temp(uint8_t temp);

    void set_spread_chance(uint8_t spread_chance);

    uint32_t * get_paleta() const;
    uint8_t * get_fogo() const;
    int get_width() const;
    int get_height() const;
    uint8_t get_paleta_size() const;
    uint8_t get_spread_chance() const;

    bool tick();
};

#endif
#include "fire_manager.hpp"

Fogo::Fogo(): fogo(nullptr), paleta(nullptr), WIDTH(0), HEIGHT(0), paleta_size(0){}

Fogo::Fogo(int Width, int Height, uint32_t* paleta, uint8_t paleta_size, uint8_t spread_chance): WIDTH(Width), HEIGHT(Height), paleta_size(paleta_size), spread_chance(spread_chance){
    if(paleta_size == 0){
        printf("Erro: Tentativa de inicializar Fogo com paleta_size == 0 - Fogo::Fogo\n");
        return;
    }
    if(spread_chance > 100){
        printf("Erro: Tentativa de inicializar Fogo com spread_chance(%i) > 100 - Fogo::Fogo\n", spread_chance);
        return;
    }
    if(spread_chance == 0){
        printf("Aviso: Fogo inicializado com spread_chance = 0 - Fogo::Fogo\n");
    }


    fogo = new uint8_t[WIDTH*HEIGHT];
    clear_temp();

    uint32_t* buffer = new uint32_t[paleta_size];
    for(int i=0; i<paleta_size; i++){
        buffer[i] = paleta[i];
    }
    this->paleta = buffer;
}

Fogo::~Fogo(){
    if(fogo != nullptr){
        delete[] fogo;
    }
    if(paleta != nullptr){
        delete[] paleta;
    }
}

void Fogo::set_paleta(uint32_t* paleta, uint8_t paleta_size){
    if(paleta_size == 0){
        printf("Erro: Tentativa de setar paleta_size = 0 - Fogo::set_paleta\n");
        return;
    }
    if(paleta_size == this->paleta_size){
        for(int i=0; i<paleta_size; i++){
            this->paleta[i] = paleta[i];
        }
        return;
    }

    for(int i=0; i<WIDTH*HEIGHT; i++){
        fogo[i] = ((fogo[i] * paleta_size) / this->paleta_size);
    }

    uint32_t* buffer = new uint32_t[paleta_size];
    for(int i=0; i<paleta_size; i++){
        buffer[i] = paleta[i];
    }
    delete[] this->paleta;
    this->paleta = buffer;
    this->paleta_size = paleta_size;
}

bool Fogo::set_temp(int x, int y, uint8_t temp){
    if(temp >= this->paleta_size){
        printf("Erro: temp(%i) superior a paleta_size(%i) - Fogo::set_temp\n", temp, this->paleta_size);
        return false;
    }
    if(x < 0 || y < 0){
        printf("Erro: Coordenadas negativas: (%i, %i) - Fogo::set_temp\n", x, y);
        return false;
    }

    if(x >= WIDTH){
        printf("Erro: Coordenada X(%i) incompativel com largura do fogo(%i) - Fogo::set_temp\n", x, WIDTH);
        return false;
    }
    if(y >= HEIGHT){
        printf("Erro: Coordenada Y(%i) incompativel com altura do fogo(%i) - Fogo::set_temp\n", y, HEIGHT);
        return false;
    }

    if(fogo == nullptr){
        printf("Erro: Vetor fogo nao inicializado - Fogo::set_temp\n");
        return false;
    }

    //FIM DA VERIFICACAO DAS ENTRADAS

    fogo[(y * WIDTH) + x] = temp;
    return true;
}

void Fogo::clear_temp(){
    if(fogo == nullptr){
        printf("Aviso: Vetor fogo nao inicializado - Fogo::clear_temp\n");
        return;
    }

    for(int i=0; i<WIDTH * HEIGHT; i++){
        fogo[i] = 0;
    }
}

void Fogo::clear_temp(uint8_t temp){
    if(fogo == nullptr){
        printf("Aviso: Vetor fogo nao inicializado - Fogo::clear_temp(uint8_t)\n");
        return;
    }
    if(temp >= this->paleta_size){
        printf("Erro: temp(%i) superior a paleta_size(%i) - Fogo::clear_temp(uint8_t)\n", temp, this->paleta_size);
        return;
    }

    for(int i=0; i<WIDTH * HEIGHT; i++){
        fogo[i] = temp;
    }
}

void Fogo::set_spread_chance(uint8_t spread_chance){
    if(spread_chance > 100){
        printf("Erro: spread_chance(%i) superior a 100 - Fogo::set_spread_chance\n", spread_chance);
        return;
    }

    this->spread_chance = spread_chance;
}

uint32_t* Fogo::get_paleta() const{
    return paleta;
}
uint8_t* Fogo::get_fogo() const{
    return fogo;
}
int Fogo::get_width() const{
    return WIDTH;
}
int Fogo::get_height() const{
    return HEIGHT;
}
uint8_t Fogo::get_paleta_size() const{
    
    return paleta_size;
}
uint8_t Fogo::get_spread_chance() const{
    return spread_chance;
}

bool Fogo::tick(){
    if(fogo == nullptr){
        printf("Erro: Vetor fogo nao inicializado - Fogo::tick\n");
        return false;
    }
    if(paleta == nullptr){
        printf("Erro: Vetor paleta nao inicializado - Fogo::tick\n");
        return false;
    }

    for(int y=0; y<HEIGHT; y++){
        if(y == HEIGHT - 1){//Ultima linha de pixeis, nao faz sentido 'olhar para baixo'

            for(int x=0; x<WIDTH; x++){
                if(fogo[(y * WIDTH) + x] == paleta_size-1){
                    //Temperatura maxima, impossivel esfriar
                    continue;
                }
    
                if((rand() % 100) < spread_chance){
                    //Mantem sua temperatura
                    continue;
                }
                else{
                    //Esfria sua temperatura
                    fogo[(y * WIDTH) + x] = (fogo[(y * WIDTH) + x] == 0)? 0 : fogo[(y * WIDTH) + x] - 1;
                }
            }
        }else{

            for(int x=0; x<WIDTH; x++){
                if(fogo[(y * WIDTH) + x] == paleta_size-1){
                    //Temperatura maxima, impossivel esfriar
                    continue;
                }
    
                if((rand() % 100) < spread_chance){
                    //Copia temperatura de baixo (sem manter maxima)
                    fogo[(y * WIDTH) + x] = (fogo[((y+1) * WIDTH) + x] == paleta_size-1)? fogo[((y+1) * WIDTH) + x]-1 : fogo[((y+1) * WIDTH) + x];
                }
                else{
                    //Esfria da temperatura de baixo
                    fogo[(y * WIDTH) + x] = (fogo[((y+1) * WIDTH) + x] == 0)? 0 : fogo[((y+1) * WIDTH) + x] - 1;
                }
            }
        }
    }
    return true;
}

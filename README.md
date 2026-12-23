# Doom fire
Neste repositório explorei a famosa simulação de fogo conhecida como "Doom fire", recriando-a em C++ usando a biblioteca SDL3 para expor os gráficos. A lógica por trás do funcionamento da janela foi
feita seguindo as instruções do tutorial [pixels in C](https://www.youtube.com/watch?v=wDWKUvTKCaw&list=WL&index=4&t=5431s).

Com essa experiência, pude aprender um pouco sobre essa biblioteca e percebi na prática o impacto resultante da aplicação de boas práticas de programação, tornando muito facil o desenvolvimento de 
novas mecânicas e a alteração daquelas já existentes, garantindo um grau de personalização que torna todo o processo muito mais educativo e lúdico.

## Instruções de compilação

No repositório já está presente o arquivo executável sob o nome de "**doom_fire.out**", no diretório bin. Caso deseje-se compilar o programa, basta rodar o comando "**make run**" no terminal a partir
do diretório raiz do repositório. Por fim, também é possível executar o comando "**make clean**" para deletar todos os arquivos gerados durante a compilação do programa.

**Note que é necessário ter instalado o compilador g++ e a biblioteca SDL3 para que a compilação seja executada com sucesso.**

## Exposição de resultados
<img width="800" height="500" alt="ScreencastFrom2026-12-2318-27-29-ezgif com-video-to-gif-converter" src="https://github.com/user-attachments/assets/fa4f59db-4d92-4e26-930d-3cd00a19a00a" />

Esse é o exemplo já compilado no executável.

---

<img width="800" height="500" alt="ScreencastFrom2026-12-2318-29-28-ezgif com-video-to-gif-converter(1)" src="https://github.com/user-attachments/assets/149d120a-ce55-4e8e-9cbe-4dc04cf507e5" />

Aqui, é usada a paleta de 6 cores ``` 0X000000, 0X335533, 0X88BB88, 0XAAEEAA, 0XDDFFDD, 0XFFFFFF ```, e a simulação é realizada a 60 FPS. A constante *FIRE_SPREAD_CHANCE* também foi alterada.

---

<img width="800" height="501" alt="ScreencastFrom2026-12-2318-46-08-ezgif com-video-to-gif-converter(1)" src="https://github.com/user-attachments/assets/36063413-25b7-4626-b51b-ed40bbe6f4ff" />

Por fim, é usada a paleta de 18 cores
``` 0x000000, 0X222222, 0X333333, 0X444444, 0X525252, 0X575757, 0X626262, 0X666677, 0X777777, 0X888888, 0X7777AA, 0X8888BB, 0X8888EE, 0X9999DD, 0x9977DD, 0XBBBBFF, 0XDDDDFF, 0XFFFFFF ```
, e a simulação é realizada a 120 FPS.

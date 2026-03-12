#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <time.h>

#define FILAS 10
#define COLUMNAS 19
#define TROFEOS_GANAR 10
#define MAX_ENEMIGOS 5

enum Estado{
    MENU,
    JUGANDO,
    INSTRUCCIONES,
    SALIR
};

char mapa[FILAS][COLUMNAS+1] = {
"###################",
"# ### #  ### ## ###",
"#                 #",
"#     #   # # # # #",
"#   # ##### #   # #",
"#       #     ### #",
"#   ### # ###   # #",
"#                 #",
"#   ##### #####   #",
"###################"
};

typedef struct{
    int x;
    int y;
    int trofeos;
}Enemigo;

Enemigo enemigos[MAX_ENEMIGOS];
int totalEnemigos = 1;

int trofeoX,trofeoY;
int pausado = 0;

void generarTrofeo(){

    int x,y;

    do{
        x = rand()%COLUMNAS;
        y = rand()%FILAS;
    }while(mapa[y][x]=='#');

    trofeoX = x;
    trofeoY = y;
}

void generarEnemigo(){

    if(totalEnemigos>=MAX_ENEMIGOS) return;

    enemigos[totalEnemigos].x = COLUMNAS-2;
    enemigos[totalEnemigos].y = FILAS-2;
    enemigos[totalEnemigos].trofeos = 0;

    totalEnemigos++;
}

void moverEnemigos(int px,int py){

    for(int i=0;i<totalEnemigos;i++){

        int nx = enemigos[i].x;
        int ny = enemigos[i].y;

        if(px > enemigos[i].x) nx++;
        else if(px < enemigos[i].x) nx--;

        if(py > enemigos[i].y) ny++;
        else if(py < enemigos[i].y) ny--;

        if(mapa[ny][nx] != '#'){
            enemigos[i].x = nx;
            enemigos[i].y = ny;
        }

        if(enemigos[i].x==trofeoX && enemigos[i].y==trofeoY){

            enemigos[i].trofeos++;

            if(enemigos[i].trofeos>=2){

                generarEnemigo();
                enemigos[i].trofeos=0;
            }

            generarTrofeo();
        }
    }
}

int verificarMuerte(int px,int py){

    for(int i=0;i<totalEnemigos;i++){

        if(enemigos[i].x==px && enemigos[i].y==py){

            system("cls");

            printf("GAME OVER\n");
            printf("Un enemigo te ha atrapado!\n");
            printf("\nPresiona una tecla...");
            getch();

            return 1;
        }
    }

    return 0;
}

void dibujarMapa(int px,int py){

    for(int y=0;y<FILAS;y++){

        for(int x=0;x<COLUMNAS;x++){

            int dibujado=0;

            if(x==px && y==py){
                printf("P");
                dibujado=1;
            }

            for(int i=0;i<totalEnemigos;i++){
                if(x==enemigos[i].x && y==enemigos[i].y){
                    printf("E");
                    dibujado=1;
                }
            }

            if(!dibujado){

                if(x==trofeoX && y==trofeoY)
                    printf("T");
                else
                    printf("%c",mapa[y][x]);
            }
        }

        printf("\n");
    }
}

void mostrarHUD(int x,int y,char tecla,int choques,int trofeos){

    printf("\nHUD\n");
    printf("Posicion X:%d Y:%d\n",x,y);
    printf("Ultima tecla: %c\n",tecla);
    printf("Choques: %d\n",choques);
    printf("Trofeos: %d / %d\n",trofeos,TROFEOS_GANAR);
}

void guardarJuego(int x,int y,int trofeos){

    FILE *f = fopen("save.txt","w");

    if(f){
        fprintf(f,"%d %d %d\n",x,y,trofeos);
        fclose(f);
    }
}

void cargarJuego(int *x,int *y,int *trofeos){

    FILE *f = fopen("save.txt","r");

    if(f){
        fscanf(f,"%d %d %d",x,y,trofeos);
        fclose(f);
        pausado=1;
    }
}

void menu(){

    system("cls");

    printf("===== LABERINTO =====\n");
    printf("1. Jugar\n");
    printf("2. Instrucciones\n");
    printf("3. Cargar partida\n");
    printf("4. Salir\n");
}

void instrucciones(){

    system("cls");

    printf("INSTRUCCIONES\n\n");
    printf("Mover con W A S D\n");
    printf("Captura trofeos\n");
    printf("Evita enemigos\n");
    printf("Los enemigos se multiplican\n");

    printf("\nPresiona una tecla...");
    getch();
}

int confirmarSalida(){

    printf("\nSalir al menu? (S/N): ");

    char r = getch();

    if(r=='s'||r=='S')
        return 1;

    return 0;
}

void reiniciarJuego(int *x,int *y,int *trofeos,int *choques){

    *x=1;
    *y=1;
    *trofeos=0;
    *choques=0;

    totalEnemigos=1;

    enemigos[0].x=COLUMNAS-2;
    enemigos[0].y=FILAS-2;
    enemigos[0].trofeos=0;

    generarTrofeo();
}

int main(){

    srand(time(NULL));

    enum Estado estado = MENU;

    int jugadorX=1;
    int jugadorY=1;

    int choques=0;
    int trofeos=0;

    char tecla='-';

    enemigos[0].x=COLUMNAS-2;
    enemigos[0].y=FILAS-2;
    enemigos[0].trofeos=0;

    generarTrofeo();

    while(estado!=SALIR){

        switch(estado){

        case MENU:

            menu();

            char op=getch();

            if(op=='1'){
                reiniciarJuego(&jugadorX,&jugadorY,&trofeos,&choques);
                estado=JUGANDO;
            }

            else if(op=='2')
                estado=INSTRUCCIONES;

            else if(op=='3'){
                cargarJuego(&jugadorX,&jugadorY,&trofeos);
                estado=JUGANDO;
            }

            else if(op=='4')
                estado=SALIR;

        break;

        case INSTRUCCIONES:

            instrucciones();
            estado=MENU;

        break;

        case JUGANDO:

            system("cls");

            dibujarMapa(jugadorX,jugadorY);
            mostrarHUD(jugadorX,jugadorY,tecla,choques,trofeos);

            if(pausado)
                printf("\n[P]Continuar [G]Guardar [M]Menu");

            tecla=getch();

            if(tecla=='p'||tecla=='P'){
                pausado=!pausado;
                break;
            }

            if(pausado){

                if(tecla=='g'||tecla=='G')
                    guardarJuego(jugadorX,jugadorY,trofeos);

                if(tecla=='m'||tecla=='M')
                    estado=MENU;

                break;
            }

            int nuevaX=jugadorX;
            int nuevaY=jugadorY;

            if(tecla=='w'||tecla=='W') nuevaY--;
            else if(tecla=='s'||tecla=='S') nuevaY++;
            else if(tecla=='a'||tecla=='A') nuevaX--;
            else if(tecla=='d'||tecla=='D') nuevaX++;
            else if(tecla=='m'||tecla=='M'){

                if(confirmarSalida())
                    estado=MENU;

                break;
            }

            if(mapa[nuevaY][nuevaX]=='#')
                choques++;
            else{
                jugadorX=nuevaX;
                jugadorY=nuevaY;
            }

            moverEnemigos(jugadorX,jugadorY);

            if(verificarMuerte(jugadorX,jugadorY)){

                reiniciarJuego(&jugadorX,&jugadorY,&trofeos,&choques);
                estado=MENU;
                break;
            }

            if(jugadorX==trofeoX && jugadorY==trofeoY){

                trofeos++;

                if(trofeos>=TROFEOS_GANAR){

                    system("cls");
                    printf("GANASTE!\n");
                    printf("Recolectaste todos los trofeos\n");

                    getch();

                    estado=MENU;
                }
                else{
                    generarTrofeo();
                }
            }

        break;

        }

    }

    printf("\nGracias por jugar\n");

    return 0;
}
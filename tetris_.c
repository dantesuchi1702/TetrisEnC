#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <conio.h>
#include <windows.h>
#include <stdbool.h>
#include <ctype.h>
#define IZQUIERDA 'A'
#define DERECHA 'D'
#define GIRAR 'Q'
#define FILAS 15
#define COLUMNAS 30
typedef struct
{
    int x;
    int y;
} coordenada;
typedef struct{
    int anclaX;
    int anclaY;
}ancla;
bool PrimeraFigura=true;
char tablero[FILAS][COLUMNAS];
void dibujar_tablero(coordenada[]);
void PosicionInicial(char[][4], coordenada[], ancla*, int*);
void posicion(coordenada[],char, ancla*);
void rotacion(char[][4],coordenada[], ancla*);
int colision(coordenada[],char);
int val_rotacion(coordenada[],char[][4],ancla*);
int linea();
void EliminarLinea(int);
int fin_juego(coordenada[]);
int main()
{
    bool band;
    coordenada figura[4]; //son las posiciones de cada bloque
    ancla pos_referencia;
    // generamos la matriz tridimensional que guarda todas las figuras del juego
    char fig_temporal[4][4];
    char figuras[7][4][4] = {
    // Figura 0: I (palo)
        {
            {' ', ' ', ' ', ' '},
            {'1', '1', '1', '1'},
            {' ', ' ', ' ', ' '},
            {' ', ' ', ' ', ' '}
        },

    // Figura 1: O (cuadrado)
        {
            {' ', '1', '1', ' '},
            {' ', '1', '1', ' '},
            {' ', ' ', ' ', ' '},
            {' ', ' ', ' ', ' '}
        },

    // Figura 2: T
        {
            {' ', '1', ' ', ' '},
            {'1', '1', '1', ' '},
            {' ', ' ', ' ', ' '},
            {' ', ' ', ' ', ' '}
        },

    // Figura 3: S
        {
            {' ', '1', '1', ' '},
            {'1', '1', ' ', ' '},
            {' ', ' ', ' ', ' '},
            {' ', ' ', ' ', ' '}
        },

    // Figura 4: Z
        {
            {'1', '1', ' ', ' '},
            {' ', '1', '1', ' '},
            {' ', ' ', ' ', ' '},
            {' ', ' ', ' ', ' '}
        },

    // Figura 5: J
        {
            {'1', ' ', ' ', ' '},
            {'1', '1', '1', ' '},
            {' ', ' ', ' ', ' '},
            {' ', ' ', ' ', ' '}
        },

    // Figura 6: L
        {
            {' ', ' ', '1', ' '},
            {'1', '1', '1', ' '},
            {' ', ' ', ' ', ' '},
            {' ', ' ', ' ', ' '}
        }
    };
    int elegida, velocidad=330, puntos=0, i,j, fin=0;
    char tecla='0';
    srand(time(NULL)); //las figuras se eligen aleatoriamente
    while(!fin){
        //bucle del juego
        if(PrimeraFigura){
            elegida=rand() % 7;
            PrimeraFigura=false;
            band=true;
            PosicionInicial(figuras[elegida],figura,&pos_referencia, &fin);
        }
        if (kbhit()){ //Lee teclas sin presionar el enter
            while(kbhit())
                tecla=toupper(getch());
            //printf("Tecla leida: %c | Codigo: %d\n", tecla, tecla);
        }
        else
            tecla='0';
        if(tecla==GIRAR){//si bien es un cambio de posicion, es un tema complejo de afrontar. Asi que lo desarrollamos por separado.
            //copiamos la matriz de la figura elegida
            if(band){
                for(i=0;i<4;i++){
                    for(j=0;j<4;j++)
                        fig_temporal[i][j]=figuras[elegida][i][j];
                }
                band=false; //jamas va a voler a entrar hasta que nazca otra figura
            }
            rotacion(fig_temporal,figura,&pos_referencia);
        }
        posicion(figura,tecla,&pos_referencia);
        if(linea()!=0){ //si el jugador completó una linea horizontal de unos, la borra, suma puntos y decrementa la velocidad
            puntos+=1000;
            if(velocidad>=30)
                velocidad-=30;
        }
        //dibujamos
        system("cls");
        printf("\t\t\t\tSCORE: %d\n",puntos);
        dibujar_tablero(figura);
        Sleep(velocidad);
    }
    printf("\nGAME OVER");
    printf("\nPUNTOS OBTENIDOS: %d",puntos);
    return 0;
}
void dibujar_tablero(coordenada figura[]){
    //en esta funcion hacemos todo el trabajo de actualizar el mapa
    int f,c,i;
    bool es_bloque;
    for(f=0;f<FILAS;f++){
        for(c=0;c<COLUMNAS;c++){
            if(f==0 || c==0 || c==COLUMNAS-1){
                printf("#");
                continue;
            }
            es_bloque=false;
            for(i=0;i<4;i++){
                if(f==figura[i].x && c==figura[i].y){
                    printf("1"); //1=bloque
                    es_bloque=true;
                    break; //encontramos un bloque, entonces salimos del for y pasamos a otra columna o fila
                }
            }
            if(es_bloque)
                continue;
            if(f==FILAS-1){ //ya que basta con que estemos en la fila 19, independientemente del valor de c
                printf("=");
                continue;
            }
            if(tablero[f][c]=='1'){
                printf("1");
                continue;
            }
            //si no cumple ninguno, imprimos " ".
            printf(" ");
        }
        printf("\n");
    }
}
void PosicionInicial(char figuras[][4], coordenada figura[], ancla *P, int *fin){
    //calculamos las posiciones de cada figura, de la forma X=x+f e Y=y+c. Siendo (0;y) posicion del tablero con "y" una columna aleatoria
    int f,c,i,columna,band=1;
    while(band){
        i=0;
        columna=rand()%(COLUMNAS-5)+1; //por lo tanto, nuestro punto del tablero es P=(0,columna)
        P->anclaX=0;
        P->anclaY=columna;
        //recorremos con dos ciclos for para asignarlos a figura
        for(f=0;f<4;f++){
            for(c=0;c<4;c++){
                if(figuras[f][c]=='1'){
                    figura[i].x=f; //siempre se suma 0, que es el elemento neutro de la suma
                    figura[i].y=columna+c;
                    i++;
                }
            }
            if(i==4) //si i=4, salimos del bucle for ya que calculamos todas las coordenadas
                break;
        }
        /*Es posible que la figura se salga de los limites del mapa.
        Por lo tanto usamos un bucle for para recorrer el vector figura y, con un if, preguntar
        si una de las 'y' se sale de los limites del mismo.*/
        if(fin_juego(figura)) //el juego termina cuando figura ya no puede aparecer en el techo
            *fin=1;
        band=colision(figura,'0'); //band=-1 o band=1: se sale del limite; band=0: coordenadas válidas
    }
}
void posicion(coordenada figura[],char tecla, ancla *P)
{
     // calculamos su posicion (la figura siempre va hacia abajo: x++)
    int i,imp;
    //primero chequeamos dos cosas: si la fila siguiente hay un bloque o se salga de los limites del mapa
    imp=colision(figura,tecla); //si imp=0, no se sale de los limites y tampoco hay un bloque a continuacion
    //Entonces, ahí actualizamos
    if(imp==1){
        //guardamos los bloques en tablero
        for(i=0;i<4;i++)
            tablero[figura[i].x][figura[i].y]='1';
        PrimeraFigura=true;
    }
    else{
        if(imp==0){
            if(tecla==IZQUIERDA){
                for(i=0;i<4;i++){
                    figura[i].x++; // Baja 1 fila
                    figura[i].y--; // Va 1 columna a la izquierda
                }
                P->anclaX++;
                P->anclaY--;
            }
            if(tecla==DERECHA){
                for(i=0;i<4;i++){
                    figura[i].x++; // Baja 1 fila
                    figura[i].y++; // Va 1 columna a la derecha
                }
                P->anclaX++;
                P->anclaY++;
            }
            if(tecla!=IZQUIERDA && tecla!=DERECHA){
            // Si no apretamos A ni D, igual sigue bajando (caída libre)
                for(i=0;i<4;i++)
                    figura[i].x++; // Baja 1 fila
                P->anclaX++;
            }
        }
        //si imp=-1, no actualizamos las coordenadas de la figura porque se sale de los límites del tablero
        if(imp==-1){
        // Chocó contra pared lateral o bloque al costado: NO se mueve en 'y', pero SÍ baja en 'x'
            for(i=0;i<4;i++)
                figura[i].x++;
            P->anclaX++;
        }
    }   
}
void rotacion(char figuras[][4],coordenada figura[],ancla *P)
{
    //1. Transponemos la matriz
    //2. Intercambiamos la columna 0 con la 3 y la columna 1 con la 2
    //3. Con dos bucles for, sumamos la coordenada nueva de cada bloque con el punto ancla P: x=anclaX+f e y=anclaY+c
    coordenada figura_temporal[4];
    char transpuesta[4][4], figura_rotada[4][4];
    int f,c,i=0,es_valido;
    for(f=0;f<4;f++){
        for(c=0;c<4;c++){
            //la transpuesta intercambia a filas por columnas y mientras tanto copiamos las coordenadas a otro vector temporal
            transpuesta[c][f]=figuras[f][c];
            if(i<4){
                figura_temporal[i].x=figura[i].x;
                figura_temporal[i].y=figura[i].y;
                i++; //una vez que i=4, no va a volver a entrar por esta condición
            }
        }
    }
    i=0; //reiniciamos
    //ahora cambiamos las columnas
    for(f=0;f<4;f++){
        for(c=0;c<4;c++)
            figura_rotada[f][3-c]=transpuesta[f][c];
    } 
    //hay que verificar si sus coordenadas nuevas no se salen del mapa. En ese caso, no actualizamos nada
    es_valido=val_rotacion(figura_temporal,figura_rotada,P);
    if(es_valido){ //Una vez rotada en sentido horario, actualizamos sus coordenadas aplicando el ultimo paso
        for(i=0;i<4;i++)
            figura[i]=figura_temporal[i];
        //ahora guardamos la figura rotada en la matriz de las figuras
        for(f=0;f<4;f++){
            for(c=0;c<4;c++)
                figuras[f][c]=figura_rotada[f][c];
        }
    }
}
int colision(coordenada figura[], char tecla){
    int k=0,y1=0;
    if(tecla==IZQUIERDA)
        y1=-1;
    if(tecla==DERECHA)
        y1=1;
    for(k=0;k<4;k++){
        if(figura[k].x+1>=FILAS-1 || tablero[figura[k].x+1][figura[k].y]=='1')
            return 1; //significa que la figura toco el piso o una figura anterior
        else{
            if((figura[k].y+y1>=COLUMNAS-1 || figura[k].y+y1<=0) || tablero[figura[k].x][figura[k].y+y1]=='1')
                return -1; //se sale del limite
        }
        //mientras que no se cumplan ninguna de las condiciones dadas, el return se mantendrá en cero.
    }   //Sin embargo, seguimos en el bucle for pra verificar que ninguna se sale o toque el piso o un bloque sig
    return 0; //en las cuatros figuras no se cumplio nada
    
}
int val_rotacion(coordenada temp[], char figura_rotada[][4],ancla *P){
    int f,c,i=0;
    for(f=0;f<4;f++){
        for(c=0;c<4;c++){
            if(figura_rotada[f][c]=='1'){
                temp[i].x=P->anclaX+f;
                temp[i].y=P->anclaY+c;
                if((temp[i].x<=0 || temp[i].x>=FILAS-1) || (temp[i].y<=0 || temp[i].y>=COLUMNAS-1) || (tablero[temp[i].x][temp[i].y]=='1'))
                    return 0; //Con que una se salga de los límites o colapse con otro bloque es suficiente
                i++;
            }
        }
        if(i==4)
            break; //Si i=4, no es necesario seguir recorriendo la matriz. Lo cual lo hace eficiente.
    }
    return 1; //Retorna un uno ya que nunca entro al if al menos una vez. Por lo tanto es válido.
}
int linea(){
    int f,c;
    bool linea_completa;
    for(f=FILAS-2;f>0;f--){
        linea_completa=true;
        for(c=1;c<COLUMNAS-1;c++){
            if(tablero[f][c]!='1'){ //si esta completa, debería ser falso siempre
                linea_completa=false;
                break; //como no hay un 1 en la fila n y columna h, salimos del for y pasamos a otra fila n-1
            }
        }
        if(linea_completa){
            //como tenemnos una línea de unos completa horizontalmente, utilizamos una funcion para borrarla
            EliminarLinea(f);
            return 1;
        }
    }
    return 0; //no encontro ninguna línea
}
void EliminarLinea(int sec_fila){
    int i,j,c;
    for(i=sec_fila-1;i>0;i--){ //retrocedemos una fila y sobreescribimos al tablero
        for(j=1;j<COLUMNAS-1;j++)
            tablero[sec_fila][j]=tablero[i][j];
        if(i==1){
            for(c=1;c<COLUMNAS-1;c++)
                tablero[1][c]=' '; //la primera línea se limpia SIEMPRE
        }
        sec_fila--;
    }
}
int fin_juego(coordenada figura[]){
    //El juego termina si la figura generada en este ciclo se superpone con otra
    int i,fin=0;
    for(i=0;i<4;i++){
        if(tablero[figura[i].x][figura[i].y]=='1')
            fin=1;
    }
    return fin;

}

#include<windows.h>
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>



#endif
/*********************************************************************************************************
 ****------INCLUDES-----
*********************************************************************************************************/
    #include "fserie.h"
    #include "utiles.h"
    #include<stdint.h>
    #include <stdio.h>
    #include<locale.h>

/*********************************************************************************************************
 ****------PROTOTIPOS_VARIABLES Y FUNCIONES-----
*********************************************************************************************************/
    volatile int16_t tbase;
    void imprimir(int x, int y, char *pal);
    void imprimirext(int x, int y, char *pal, void *font);

    float adquirir(float);
               //static void key(unsigned char key, int x, int y);
    static void key(unsigned char key, int x, int y);

    void pantalla();
    void mousepress(int button, int state, int x, int y);

    int mouse_x,mouse_y,WINDOWSIZE;


    volatile bool fgraf=true;

/*********************************************************************************************************
 ****------FUNCIONES-----
*********************************************************************************************************/
    /************************************************
    ****------RESIZE-----
    ************************************************/
        static void resize(int width, int height)
        {
            glViewport(0, 0, width, height);

            glClearColor(0,0.8,0.8,1);
            glClear(GL_COLOR_BUFFER_BIT);
            pantalla();
            // glMatrixMode(GL_PROJECTION);
            //glLoadIdentity();
            //glFrustum(-ar, ar, -1.0, 1.0, 2.0, 100.0);

            //glMatrixMode(GL_MODELVIEW);
            //glLoadIdentity() ;
            glFlush();
        }

    /************************************************
    ****------DIBUJAR-----
    ************************************************/
        static void dibujar()
        {
            //float t;
            float Tm,Tm0;
            static float t=0;
            static int reta=0;
            static float Tmant=20;
            static float tant=0;
            int16_t cmux;
            //se reemplazo el while por un if
            //pues gluTmainloop repite  a la función

            if(t==0)
            {

                glClearColor(0,0.8,0.8,1);
                glClear(GL_COLOR_BUFFER_BIT);

                pantalla();
            }

            glLineWidth(1);
            //glPointSize(1);
            glColor3f(0,0,0);

            //******comienzo del dibujo de grafico basado en punros****

            if(t<600)
            {

                glBegin(GL_LINES);
                Tm=adquirir(t);

                if(Tm > -1000)
                {
                    glVertex2f(tant,Tmant*2.0);
                    glVertex2f(t,Tm*2.0);

                    Tmant=Tm;
                    tant=t;
                    t=t+1;
                }

                glEnd();

            }else{
                t=0;
                tant=0;
            }

            glFlush();
            // }
            //******fin del grafico de puntos

            glutPostRedisplay();
        }

    /************************************************
    ****------MAIN-----
    ************************************************/

int main(int argc, char *argv[])
{
//****Aqui va el menu de ingreso del puerto serie y
//y el llamado a initserie***



 tbase=10;//tiempo base de 10 mseg si usa timer0
            gotoxy(25,5);
            printf("Tiempo base:%3d",tbase);

    char cr;
    int puerto,datov1;

    unsigned char buff[2];
    bool entro;

    float V0,T0;

    setcolor(BLANCO,NEGRO);
    clrscr();
    gotoxy(2,2);
    printf("Pulse x para salir");

             gotoxy(2,4);
             printf("Ingrese Puerto COM");scanf("%d",&puerto);
    initserie(puerto,9600);

    cursoroff();

  glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_RGB|GLUT_SINGLE);

     glutInitWindowSize(650,650);

    glutInitWindowPosition(650,0);
    glutCreateWindow("graficos para el Proyecto");
    glutReshapeFunc(resize);
    gluOrtho2D(-50,650,-100,220);

    glutKeyboardFunc(key);
    glutDisplayFunc(dibujar);
      glutMainLoop();
            gotoxy(2,2);
            printf("pulse x para salir, e para tiempo de muestreo de 10 mseg y r para tiempo de muestreo de 100 mseg");



cursoron();
closeserie();
 return 0;
}

/*
        int main(int argc, char *argv[])
        {

            //****Aqui va el menu de ingreso del puerto serie y
            //y el llamado a initserie***
            int puerto,datov;

            unsigned char buff[2];

            bool entro;
            char cr;
            float Vm,Tm;
            setcolor(BLANCO,PURPURA);
            clrscr();
            setlocale(LC_ALL,"");//cambiar por setlocale(LC_ALL,"sp"); si no funciona
            gotoxy(2,2);
            printf("pulse x para salir, e para tiempo de muestreo de 10 mseg y r para tiempo de muestreo de 100 mseg");

             gotoxy(2,4);
             printf("Ingrese Puerto COM");scanf("%d",&puerto);
             initserie(puerto,9600);

            cr=' ';
            cursoroff();

            tbase=10;//tiempo base de 10 mseg si usa timer0 configurado en 1 mseg
            gotoxy(25,5);
            printf("Tiempo base:%3d",tbase);

              glutInit(&argc, argv);

                glutInitDisplayMode(GLUT_RGB|GLUT_SINGLE);

                 glutInitWindowSize(600,600);

                glutInitWindowPosition(700,0);
                glutCreateWindow("graficos para el Proyecto");
                glutReshapeFunc(resize);
                gluOrtho2D(-30,600,-100,230);

                glutKeyboardFunc(key);
                glutDisplayFunc(dibujar);
                  glutMainLoop();

            cursoron();
            closeserie();
            return 0;
        }
*/
    /************************************************
    ****------TECLADO-----
    ************************************************/
        typedef enum
        {
            EST_IDLE,
            EST_EDIT_H_SUP,
            EST_EDIT_H_INF,
            EST_EDIT_A_SUP,
            EST_EDIT_A_INF,
            EST_EDIT_TEMP
        } estado_t;
                        static estado_t estado = EST_IDLE;
            static char buffer[20];
            static int index = 0;

// val: one of EST_EDIT_* (o mejor pasar directamente el comando char)
// new_val: float valor a enviar
        void set_parametros(uint8_t val, float new_val)
        {
            char aux[32];
            int entero10 = (int)(new_val * 10.0f); // 30.9 -> 309

            switch (val)
            {
                case EST_EDIT_H_SUP:
                    seriewritestr("a");
                    sprintf(aux, "%d\n", entero10);
                    seriewritestr(aux);
                    break;

                case EST_EDIT_H_INF:
                    seriewritestr("s");
                    sprintf(aux, "%d\n", entero10);
                    seriewritestr(aux);
                    break;

                case EST_EDIT_A_SUP:
                    seriewritestr("d");
                    sprintf(aux, "%d\n", entero10);
                    seriewritestr(aux);
                    break;

                case EST_EDIT_A_INF:
                    seriewritestr("f");
                    sprintf(aux, "%d\n", entero10);
                    seriewritestr(aux);
                    break;

                default:
                    // nada
                    break;
            }
        }

        static void teclado(unsigned char key)
        {
            if (key == '\n' || key == '\r')
            {
                    // set_parametros(EST_EDIT_H_SUP, valor);

                 // estado = EST_EDIT_H_SUP;
                index = 0;
                buffer[0] = '\0';

                gotoxy(10,25);
                printf("                                                        ");

                // limpio teclado
            }
            if (key == 'A')
            {
                 estado = EST_EDIT_H_SUP;
                index = 0;
                buffer[0] = '\0';

                gotoxy(10,25);
                printf("EDITAR HYSTERESIS SUPERIOR: ");

                // limpio teclado
            }
            if (key == 'S')
            {
                 estado = EST_EDIT_H_INF;
                index = 0;
                buffer[0] = '\0';

                gotoxy(10,25);
                printf("EDITAR HYSTERESIS INFERIOR: ");

                // limpio teclado
            }
            if (key == 'D')
            {
                 estado = EST_EDIT_A_SUP;
                index = 0;
                buffer[0] = '\0';

                gotoxy(10,25);
                printf("EDITAR ALARMA SUPERIOR:            ");

                // limpio teclado
            }
            if (key == 'F')
            {
                 estado = EST_EDIT_A_INF;
                index = 0;
                buffer[0] = '\0';

                gotoxy(10,25);
                printf("EDITAR ALARMA INFERIOR:             ");

                // limpio teclado
            }
        }


        static void key(unsigned char key, int x, int y)
        {
            // short-cuts / comandos globales
            switch (key)
            {
                case 27:
                case 'x':
                    exit(0);
                    break;
                case 'e':
                    seriewritestr("A");
                    tbase = 10;
                    return;
                case 'r':
                    seriewritestr("B");
                    tbase = 100;
                    return;
            }

            // Si estamos en IDLE, comprobamos teclas para abrir edición
            if (estado == EST_IDLE)
            {
                if (key == 'A' || key == 'a')
                {
                    estado = EST_EDIT_H_SUP;
                    index = 0; buffer[0] = '\0';
                    gotoxy(10,25); printf("EDITAR HYSTERESIS SUPERIOR:         ");
                    return;
                }
                if (key == 'S' || key == 's')
                {
                    estado = EST_EDIT_H_INF;
                    index = 0; buffer[0] = '\0';
                    gotoxy(10,25); printf("EDITAR HYSTERESIS INFERIOR:         ");
                    return;
                }
                if (key == 'D' || key == 'd')
                {
                    estado = EST_EDIT_A_SUP;
                    index = 0; buffer[0] = '\0';
                    gotoxy(10,25); printf("EDITAR ALARMA SUPERIOR:         ");
                    return;
                }
                if (key == 'F' || key == 'f')
                {
                    estado = EST_EDIT_A_INF;
                    index = 0; buffer[0] = '\0';
                    gotoxy(10,25); printf("EDITAR ALARMA INFERIOR:         ");
                    return;
                }
                // si no fue ninguna, salimos
                return;
            }

            // Si llegamos acá, estamos en modo edición (uno de los EST_EDIT_*)
            // Manejo común: digits, '.', backspace, enter, ESC para cancelar
            if (key == '\r' || key == '\n')
            {
                gotoxy(10,25); printf("                                                      ");

                // confirmar y enviar
                buffer[index] = '\0';
                float valor = atof(buffer);

                // Mostrar solo lo que confirmamos (según tu pedido)
                switch (estado)
                {
                    case EST_EDIT_H_SUP:
                        gotoxy(10,25); printf("EDITAR HYSTERESIS SUPERIOR: %.1f     ", valor);
                        set_parametros(EST_EDIT_H_SUP, valor);
                        break;
                    case EST_EDIT_H_INF:
                        gotoxy(10,25); printf("EDITAR HYSTERESIS INFERIOR: %.1f     ", valor);
                        set_parametros(EST_EDIT_H_INF, valor);
                        break;
                    case EST_EDIT_A_SUP:
                        gotoxy(10,25); printf("EDITAR ALARMA SUPERIOR: %.1f     ", valor);
                        set_parametros(EST_EDIT_A_SUP, valor);
                        break;
                    case EST_EDIT_A_INF:
                        gotoxy(10,25); printf("EDITAR ALARMA INFERIOR: %.1f     ", valor);
                        set_parametros(EST_EDIT_A_INF, valor);
                        break;
                    default: break;
                }

                // vuelta al IDLE después de confirmar
                estado = EST_IDLE;
                index = 0;
                buffer[0] = '\0';
                return;
            }

            // ESC cancela la edición
            if (key == 27) // ESC
            {
                estado = EST_IDLE;
                index = 0;
                buffer[0] = '\0';
                gotoxy(10,25); printf("                                                        ");
                return;
            }

            // Backspace (ASCII 8 o 127 según sistema)
            if ((key == 8 || key == 127) && index > 0)
            {
                index--;
                buffer[index] = '\0';
                gotoxy(10,25); printf("EDITAR ... %s   ", buffer); // actualizar
                return;
            }

            // Si es cifra o punto, la agregamos
            if ((key >= '0' && key <= '9') || key == '.')
            {
                if (index < (int)sizeof(buffer)-1)
                {
                    buffer[index++] = key;
                    buffer[index] = '\0';
                }
                // mostrar el buffer en la misma posición según el estado actual
                switch (estado)
                {
                    case EST_EDIT_H_SUP:
                        gotoxy(10,25); printf("EDITAR HYSTERESIS SUPERIOR: %s     ", buffer);
                        break;
                    case EST_EDIT_H_INF:
                        gotoxy(10,25); printf("EDITAR HYSTERESIS INFERIOR: %s     ", buffer);
                        break;
                    case EST_EDIT_A_SUP:
                        gotoxy(10,25); printf("EDITAR ALARMA SUPERIOR: %s     ", buffer);
                        break;
                    case EST_EDIT_A_INF:
                        gotoxy(10,25); printf("EDITAR ALARMA INFERIOR: %s     ", buffer);
                        break;
                    default:
                        break;
                }
                return;
            }

            // cualquier otra tecla la ignoramos
        }

    /************************************************
    ****------ESCCRIBIR-----
    ************************************************/
        void mousepress(int button, int state, int x, int y)
        {
            if(state == GLUT_DOWN)
            {
                mouse_x = x;
                mouse_y = y;
                //(x,y) are in window coordinates, where the origin is in the upper
                //left corner; our reference system has the origin in lower left
                //corner, this means we have to reflect y
                mouse_y = WINDOWSIZE - mouse_y;
                //printf("mouse pressed at (%d,%d)\n", mouse_x, mouse_y);
            }

            glutPostRedisplay();
        }

    /************************************************
    ****------ADQUIRIR-----
    ************************************************/
        /********************************************
        ****------DECORACIÓN-----
        ********************************************/
            void decoracion()
            {
                    /////////SETEO--------------------------------------------------------------

                gotoxy(4,5);
                printf("PARA EDITAR:  ");
                gotoxy(4,7);    printf("HISTERESIS");
                gotoxy(6,8);    printf("SUPERIOR: A");
                gotoxy(6,9);    printf("INFERIOR: S");

                gotoxy(4,11);    printf("ALARMAS");
                gotoxy(6,12);    printf("SUPERIOR: D");
                gotoxy(6,13);    printf("INFERIOR: F");

                gotoxy(4,15);    printf("TEMPERATURA: G");

                            gotoxy(4,4);    printf("--------------");
                            gotoxy(0,4);    printf("  #");   gotoxy(18,4);    printf("#   ");
                            gotoxy(3,5);    printf("|");    gotoxy(18,5);    printf("|");
                            gotoxy(3,6);    printf("|");    gotoxy(18,6);    printf("|");
                            gotoxy(3,7);    printf("|");    gotoxy(18,7);    printf("|");
                            gotoxy(3,8);    printf("|");    gotoxy(18,8);    printf("|");
                            gotoxy(3,9);    printf("|");    gotoxy(18,9);    printf("|");
                            gotoxy(3,10);  printf("|");    gotoxy(18,10);  printf("|");
                            gotoxy(3,11);  printf("|");    gotoxy(18,11);  printf("|");
                            gotoxy(3,12);  printf("|");    gotoxy(18,12);  printf("|");
                            gotoxy(3,13);  printf("|");    gotoxy(18,13);  printf("|");
                            gotoxy(3,14);  printf("|");   gotoxy(18,14);   printf("|");
                            gotoxy(3,15);  printf("|");   gotoxy(18,15);   printf("|");
                            gotoxy(3,16);  printf("#");   gotoxy(18,16);  printf("#");
                            gotoxy(4,16);  printf("--------------");

                    /////////HYSTERESIS--------------------------------------------------------------

                            gotoxy(29,7);    printf("---------------------");
                            gotoxy(28,7);    printf("#");   gotoxy(50,7);    printf("#");
                            gotoxy(28,8);    printf("|");    gotoxy(50,8);    printf("|");
                            gotoxy(28,9);    printf("|");    gotoxy(50,9);    printf("|");
                            gotoxy(28,10);  printf("|");    gotoxy(50,10);  printf("|");
                            gotoxy(28,11);  printf("|");    gotoxy(50,11);  printf("|");
                            gotoxy(28,12);  printf("#");   gotoxy(50,12);  printf("#");
                            gotoxy(29,12);  printf("---------------------");

                    /////////ALARMAS-------------------------------------------------------------------

                            gotoxy(55,7);    printf("---------------------");
                            gotoxy(54,7);    printf("#");   gotoxy(77,7);    printf("#");
                            gotoxy(54,8);    printf("|");    gotoxy(77,8);    printf("|");
                            gotoxy(54,9);    printf("|");    gotoxy(77,9);    printf("|");
                            gotoxy(54,10);  printf("|");    gotoxy(77,10);  printf("|");
                            gotoxy(54,11);  printf("|");    gotoxy(77,11);  printf("|");
                            gotoxy(54,12);  printf("#");   gotoxy(77,12);  printf("#");
                            gotoxy(55,12);  printf("---------------------");


            }

        float adquirir(float tx)
        {
            static float Tmmm=0;//se declara para utilizar el algoritmo de la media movil
            float alfa;//se declara para utilizar el algoritmo de la media movil
            float V0,T0;
            bool entro;
            uint16_t datov;

            uint16_t hyst_sup; float hyste_superior;
            uint16_t hyst_inf;   float hyste_inferior;

            uint16_t alrm_sup; float alarma_superior;
            uint16_t alrm_inf;   float alarma_inferior;

            uint16_t temp_set; float temperatura_seteada;
            uint16_t temp_set_dec;

            uint8_t unidad;

            unsigned char buff[15];
            alfa=0.05;//valor recomendado se alfa si utilza media movil

            // static float val_prueba = 24; //variable de prueba

                entro=seriereadstr(buff,15);

                                    decoracion();
                if(entro)
                {

                    //////////////////////////////////////////////////
                    //----INICIO----TEMPERATURA REAL
                        datov=(((int)buff[0]) << 8) + buff[1];
                    //----FIN----TEMPERATURA REAL
                    //////////////////////////////////////////////////
                    //----INICIO----HYSTERESIS
                        gotoxy(29,8);printf("NIVELES DE HISTERESIS");
                        //---SUPERIOR-----------------------------------
                            hyst_sup=(((int)buff[2]) << 8) + buff[3];
                            hyste_superior = (float)hyst_sup/10;

                            // Tmmm = Tmmm + alfa * (T0 - Tmmm);
                            gotoxy(30,10);printf("SUPERIOR = %.1f     " ,hyste_superior);

                        //---INFERIOR-----------------------------------
                            hyst_inf=(((int)buff[4]) << 8) + buff[5];
                            hyste_inferior = (float)hyst_inf/10;

                            // Tmmm = Tmmm + alfa * (T0 - Tmmm);
                            gotoxy(30,11);printf("INFERIOR = %.1f     ", hyste_inferior);


                    //----FIN----HYSTERESIS
                    //////////////////////////////////////////////////
                    //----INICIO----ALARMAS
                        gotoxy(55,8);printf("NIVELES DE ALARMAS");
                        //---SUPERIOR-----------------------------------
                            alrm_sup=(((int)buff[6]) << 8) + buff[7];
                            alarma_superior = (float)alrm_sup/10;

                            // Tmmm = Tmmm + alfa * (T0 - Tmmm);
                            gotoxy(56,10);printf("SUPERIOR = %.1f     ", alarma_superior);

                        //---INFERIOR-----------------------------------
                            alrm_inf=(((int)buff[8]) << 8) + buff[9];
                            alarma_inferior = (float)alrm_inf/10;

                            // Tmmm = Tmmm + alfa * (T0 - Tmmm);
                            gotoxy(56,11);printf("INFERIOR = %.1f     ", alarma_inferior);

                    //----FIN----ALARMAS
                    //////////////////////////////////////////////////
                    //----INICIO----TEMPERATURA SET

                        temp_set=(((int)buff[10]) << 8) + buff[11];

                        temp_set_dec=(((int)buff[12]) << 8) + buff[13];
                        temperatura_seteada = (float)temp_set+(float)temp_set_dec/10;


                        gotoxy(30,14);printf("TEMPERATURA SETEADA = %.1f C.%   ",temperatura_seteada);

                    //----FIN----TEMPERATURA SET
                    //////////////////////////////////////////////////
                    //----INICIO---- UNIDAD
                        unidad = buff[14];
                        if(unidad == 1)
                        {
                            gotoxy(20,20);printf("UNIDAD: FAHRANHEIT  ");
                                T0=datov/1000;
                                Tmmm = Tmmm + alfa * (T0 - Tmmm);
                                gotoxy(30,16);printf("TEMPERATURA MEDIDA = %.1f F   ",Tmmm);
                        }else{
                            gotoxy(20,20);printf("UNIDAD: CELSIUS        ");

                                T0=datov/100;
                                Tmmm = Tmmm + alfa * (T0 - Tmmm);
                                gotoxy(30,16);printf("TEMPERATURA MEDIDA = %.1f C   ",Tmmm);
                        }
                    //----FIN----TEMPERATURA SET
                    //////////////////////////////////////////////////

                }

            if(entro)
                return(Tmmm);
            else
                return(-1000);
        }

    /************************************************
    ****------PANTALLA-----
    ************************************************/
        void pantalla()
        {
            char NUM[8];
            int8_t xi;
            int16_t i;
            xi=1;


            //ahora dibujar loa cuadricula***
            glLineWidth(1);
            glColor3f(1.0,1.0,1.0);
            glBegin(GL_LINES);
            //imprimir(300,100,"Graficas");

            for(i=0;i<30;i++)
            {
                glVertex2i(xi+(i+1)*20,-600);
                glVertex2i(xi+(i+1)*20,600);
            }


            for(i=0;i<60;i++)
            {
                glVertex2i(xi ,-600+(i+1)*20);
                glVertex2i(600,-600+(i+1)*20);
            }

            glEnd();

            //ahora dibujar los  ejes***
            glLineWidth(4);
            glColor3f(1,0,0);

            glBegin(GL_LINES);
            glVertex2i(xi,-600);
            glVertex2i(xi,600);
            glVertex2i(xi,0);
            glVertex2i(600,0);

            glEnd();
            //imprimir numeros del ejex
            for(i=0;i<31;i++)
            {
                glColor3f(0,0,0);
                sprintf(NUM,"%d",i);
                imprimirext(20*i,-20,NUM,GLUT_BITMAP_HELVETICA_10);
            }
            //imprimir numeros del eje y
            for(i=-15;i<15;i++)
            {
                glColor3f(0,0,0);
                sprintf(NUM,"%2d",i*10);
                imprimirext(-20,20*i,NUM,GLUT_BITMAP_HELVETICA_10);
            }


            glColor3f(1,0,0);

            imprimirext(300,-50,"Graficas",GLUT_BITMAP_8_BY_13);
        }

    /************************************************
    ****------COORDENADAS-----
    ************************************************/
        void ejes()
        {
            int8_t xi;
            xi=1;

            glLineWidth(4);
            glColor3f(1,0,0);
            glBegin(GL_LINES);

            glVertex2i(xi,-600);
            glVertex2i(xi,600);

            glVertex2i(xi,0);
            glVertex2i(600,0);

            glEnd();
        }


    /************************************************
    ****------IMPRIMIR-----
    ************************************************/
        void imprimir(int x, int y, char *pal)
        {
            int MAXPAL, ct;

            glRasterPos2f(x, y);
            MAXPAL = strlen(pal);
            ct=0;

            while(ct<MAXPAL)
            {
                glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, pal[ct]);
                ct++;
            }
        }

    /************************************************
    ****------IMPRIMIR TEXTO-----
    ************************************************/
        void imprimirext(int x, int y, char *pal,void *font)
        {
            int MAXPAL, ct;

            glRasterPos2f(x, y);
            MAXPAL = strlen(pal);
            ct=0;

            while(ct<MAXPAL)
            {
                glutBitmapCharacter(font, pal[ct]);
                ct++;
            }
        }





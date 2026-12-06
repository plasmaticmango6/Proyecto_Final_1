/*
nombre del proyecto: Proyecto final Menu de control de trabajadores
objetivo:
 crear un menu para administrar a los trabajadores de una empresa
número de equipo:
nombres completos de los integrantes:
 - Macias Silva Axel Ezequiel
 - Pacheco Juarez Alejandro
 - Perez Reyes Olga Dafne
carrera, semestre y grupo:
 Ingenieria en Computacion Inteligente, 1er semestre, 1 - A
materia:
 Lenguajes de Computacion I
nombre de la profesora:
 Rosalinda Avendaño Lopez
fecha de elaboración:
periodo escolar:
*/

/*comandos para subir sus cambios a github
git add .
git commit -m "comentario que mencione los cambios realizados"
git push*/

/*comandos para actualizar el codigo, en caso de que haya un cambio
git status
git pull*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

// el locale y el windows es para los acentos, depende de en que sistema operativo esten usando usen locale o windows
// #include <locale.h>
// #include <windows.h>

// colores y limpiar pantalla
#define LIMPIAR_PANTALLA printf("\033[2J\033[H")
#define AMARILLO "\033[1;33m"
#define CYAN "\x1B[36m"
#define AZUL "\x1B[34m"
#define VERDE "\033[1;32m"
#define ROJO "\033[1;31m"
#define NARANJA "\x1B[38;2;255;128;0m"
#define REINICIAR_COLOR "\033[0m"

void gotoxy(int x, int y)
{
    if (x < 1 || y < 1)
        return;

    printf("\033[%d;%dH", y, x);
}

// Compara dos cadenas ignorando mayusculas/minusculas.
// Retorna 1 si son iguales, 0 si no.
int compararSinMayusculas(const char *a, const char *b)
{
    while (*a && *b)
    {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

int generarNombre(char resultado[], size_t capacidadResultado, const char nombres[][30], size_t cantidadNombres, const char apellidos[][30], size_t cantidadApellidos)
{
    if (cantidadNombres == 0 || cantidadApellidos == 0 || capacidadResultado == 0)
        return 0;

    size_t indiceNombre = (size_t)rand() % cantidadNombres;
    size_t indiceApellido = (size_t)rand() % cantidadApellidos;
    size_t indiceApellido2 = (size_t)rand() % cantidadApellidos;
    int caracteresEscritos = snprintf(resultado, capacidadResultado, "%s %s %s", nombres[indiceNombre], apellidos[indiceApellido], apellidos[indiceApellido2]);

    return caracteresEscritos >= 0 && (size_t)caracteresEscritos < capacidadResultado;
}

int generarTrabajador(const char nombres[][30], size_t cantidadNombres, const char apellidos[][30], size_t cantidadApellidos, char trabajadores[][70], int claves[], float salarios[])
{
    for (size_t i = 0; i < 10; i++)
    {
        if (!generarNombre(trabajadores[i], sizeof(trabajadores[i]), nombres, cantidadNombres, apellidos, cantidadApellidos))
        {
            fprintf(stderr, ROJO "No se pudo generar el nombre del trabajador.\n" REINICIAR_COLOR);
            return 1;
        }

        salarios[i] = (float)(rand() % 15000 + 5000);
        claves[i] = rand() % 9000 + 1000;
    }

    return 0;
}

void mostrarUnTrabajador(const char trabajadores[][70], const int claves[], const float salarios[], size_t cantidadTrabajadores, size_t posicionTrabajador)
{
    if (posicionTrabajador >= cantidadTrabajadores)
    {
        printf(ROJO "La posicion del trabajador no es valida.\n" REINICIAR_COLOR);
        return;
    }

    printf(VERDE "\nTrabajador: " AZUL "%s\n", trabajadores[posicionTrabajador]);
    printf(NARANJA "Salario: " AZUL "$%.2f\n", salarios[posicionTrabajador]);
    printf(NARANJA "Clave / ID: " AZUL "%d\n" REINICIAR_COLOR, claves[posicionTrabajador]);
}

int buscarRegistro(const char trabajadores[][70], const int claves[], const float salarios[], size_t cantidadTrabajadores)
{
    char tipoBusqueda;
    int trabajadorSeleccionado = -1;
    printf(CYAN "\n--Búsqueda de trabajador--\n" REINICIAR_COLOR);
    printf(AMARILLO "Buscar por nombre (N) o por clave (C): " REINICIAR_COLOR);
    if (scanf(" %c", &tipoBusqueda) != 1)
    {
        printf(ROJO "No se pudo leer el tipo de busqueda.\n" REINICIAR_COLOR);
        return -1;
    }

    int caracter;
    while ((caracter = getchar()) != '\n' && caracter != EOF)
    {
    }

    size_t coincidencias = 0;
    do
    {
        coincidencias = 0;
        if (tipoBusqueda == 'N' || tipoBusqueda == 'n')
        {
            char nombreBuscado[70];
            printf(AMARILLO "Ingrese el nombre completo: " REINICIAR_COLOR);
            if (fgets(nombreBuscado, sizeof(nombreBuscado), stdin) == NULL)
            {
                printf(ROJO "No se pudo leer el nombre.\n" REINICIAR_COLOR);
                return -1;
            }
            nombreBuscado[strcspn(nombreBuscado, "\n")] = '\0';

            for (size_t i = 0; i < cantidadTrabajadores; i++)
            {
                if (strcmp(trabajadores[i], "-") != 0 && strcmp(trabajadores[i], nombreBuscado) == 0)
                {
                    mostrarUnTrabajador(trabajadores, claves, salarios, cantidadTrabajadores, i);
                    trabajadorSeleccionado = i;
                    coincidencias++;
                }
            }
        }
        else if (tipoBusqueda == 'C' || tipoBusqueda == 'c')
        {
            int claveBuscada;
            printf(AMARILLO "Ingrese la clave: " REINICIAR_COLOR);
            if (scanf("%d", &claveBuscada) != 1)
            {
                printf(ROJO "No se pudo leer la clave.\n" REINICIAR_COLOR);
                return -1;
            }

            for (size_t i = 0; i < cantidadTrabajadores; i++)
            {
                if (strcmp(trabajadores[i], "-") != 0 && claves[i] == claveBuscada)
                {
                    mostrarUnTrabajador(trabajadores, claves, salarios, cantidadTrabajadores, i);
                    trabajadorSeleccionado = i;
                    coincidencias++;
                }
            }
        }
        else
        {
            printf(ROJO "Opcion de busqueda no valida.\n" REINICIAR_COLOR);
            return -1;
        }

        if (coincidencias == 0)
        {
            printf(ROJO "No se encontro ningun trabajador con ese dato.\n" REINICIAR_COLOR);
        }
    } while (coincidencias != 1);

    return trabajadorSeleccionado;
}

void controlTrabajador(char trabajadores[][70], int claves[], float salarios[], size_t cantidadTrabajadores, int indiceTrabajador, char opMenu)
{
    if (opMenu == 'C' || opMenu == 'c')
    {
        if (indiceTrabajador < 0 || (size_t)indiceTrabajador >= cantidadTrabajadores)
        {
            printf(ROJO "La posicion disponible no es valida.\n" REINICIAR_COLOR);
            return;
        }

        printf(CYAN "\n--Insertar un nuevo trabajador--\n" REINICIAR_COLOR);
        int caracter;
        while ((caracter = getchar()) != '\n' && caracter != EOF)
        {
        }

        char nombreNuevo[70];
        printf(AMARILLO "Ingrese el nombre completo: " REINICIAR_COLOR);
        if (fgets(nombreNuevo, sizeof(nombreNuevo), stdin) == NULL)
        {
            printf(ROJO "No se pudo leer el nombre.\n" REINICIAR_COLOR);
            return;
        }

        size_t longitudNombre = strcspn(nombreNuevo, "\n");
        if (nombreNuevo[longitudNombre] == '\n')
        {
            nombreNuevo[longitudNombre] = '\0';
        }
        else
        {
            int caracterSiguiente = getchar();
            if (caracterSiguiente != '\n' && caracterSiguiente != EOF)
            {
                while ((caracter = getchar()) != '\n' && caracter != EOF)
                {
                }
                printf(ROJO "El nombre ingresado es demasiado largo.\n" REINICIAR_COLOR);
                return;
            }
        }

        if (nombreNuevo[0] == '\0' || strcmp(nombreNuevo, "-") == 0)
        {
            printf(ROJO "Ingrese un nombre valido.\n" REINICIAR_COLOR);
            return;
        }

        // Rechazar nombre duplicado
        for (size_t i = 0; i < cantidadTrabajadores; i++) 
        {
            if (strcmp(trabajadores[i], "-") != 0 &&
                compararSinMayusculas(trabajadores[i], nombreNuevo))
            {
                printf(ROJO "El nombre ya está registrado para otro trabajador.\n" REINICIAR_COLOR);
                return;
            }
        }

        int claveNueva;
        printf(AMARILLO "Ingrese la clave: " REINICIAR_COLOR);
        if (scanf("%d", &claveNueva) != 1)
        {
            while ((caracter = getchar()) != '\n' && caracter != EOF)
            {
            }
            printf(ROJO "No se pudo leer la clave.\n" REINICIAR_COLOR);
            return;
        }

        // Rechazar clave duplicada
        for (size_t i = 0; i < cantidadTrabajadores; i++)
        {
            if (strcmp(trabajadores[i], "-") != 0 && claves[i] == claveNueva)
            {
                printf(ROJO "La clave ya está registrada para otro trabajador.\n" REINICIAR_COLOR);
                return;
            }
        }

        float salarioNuevo;
        printf(AMARILLO "Ingrese el salario: " REINICIAR_COLOR);
        if (scanf("%f", &salarioNuevo) != 1)
        {
            while ((caracter = getchar()) != '\n' && caracter != EOF)
            {
            }
            printf(ROJO "No se pudo leer el salario.\n" REINICIAR_COLOR);
            return;
        }

        strcpy(trabajadores[indiceTrabajador], nombreNuevo);
        claves[indiceTrabajador] = claveNueva;
        salarios[indiceTrabajador] = salarioNuevo;

        printf(VERDE "Trabajador agregado correctamente.\n" REINICIAR_COLOR);
    }
    else if (opMenu == 'D' || opMenu == 'd')
    {
        if (indiceTrabajador < 0 || (size_t)indiceTrabajador >= cantidadTrabajadores || strcmp(trabajadores[indiceTrabajador], "-") == 0)
        {
            printf(ROJO "No se selecciono un trabajador valido para eliminar.\n" REINICIAR_COLOR);
            return;
        }

        trabajadores[indiceTrabajador][0] = '-';
        trabajadores[indiceTrabajador][1] = '\0';
        claves[indiceTrabajador] = 0;
        salarios[indiceTrabajador] = 0.0f;
        printf(CYAN "\n--Eliminar un trabajador--\n" REINICIAR_COLOR);
        printf(VERDE "Trabajador eliminado correctamente.\n" REINICIAR_COLOR);
    }
    else if (opMenu == 'E' || opMenu == 'e')
    {
        if (indiceTrabajador < 0 || (size_t)indiceTrabajador >= cantidadTrabajadores || strcmp(trabajadores[indiceTrabajador], "-") == 0)
        {
            printf(ROJO "No se selecciono un trabajador valido para modificar.\n" REINICIAR_COLOR);
            return;
        }

        printf(CYAN "\n--Modificar un trabajador--\n" REINICIAR_COLOR);
        int caracter;
        char mod;
        printf(AMARILLO "\n¿ Que desea modificar ?\nNombre (N)\nClave(C)\nSalario(S)\nOpcion: " REINICIAR_COLOR);
        if (scanf(" %c", &mod) != 1)
        {
            printf(ROJO "No se pudo leer la opcion de modificacion.\n" REINICIAR_COLOR);
            return;
        }

        /*
         * El cuerpo de este do-while se ejecuta exactamente una vez
         * Dentro del bucle no hay ninguna relectura de mod.
         *
         * CORRECIONES
         * - Se elimino el do…while (nunca se repetia: `mod` solo se lee una vez).
         * - Se elimino la bandera `modificacionRealizada` (era código muerto).
         * - El mensaje de exito se imprime dentro de cada case valido.
         * - El default usa break en lugar de return  */
        
switch (mod)
        {
        case 'N':
        case 'n':
        {
            while ((caracter = getchar()) != '\n' && caracter != EOF)
            {
            }

            char nombreNuevo[70];
            printf(AMARILLO "Ingrese el nuevo nombre: " REINICIAR_COLOR);
            if (fgets(nombreNuevo, sizeof(nombreNuevo), stdin) == NULL)
            {
                printf(ROJO "No se pudo leer el nombre.\n" REINICIAR_COLOR);
                return;
            }

            size_t longitudNombre = strcspn(nombreNuevo, "\n");
            if (nombreNuevo[longitudNombre] == '\n')
            {
                nombreNuevo[longitudNombre] = '\0';
            }
            else
            {
                int caracterSiguiente = getchar();
                if (caracterSiguiente != '\n' && caracterSiguiente != EOF)
                {
                    while ((caracter = getchar()) != '\n' && caracter != EOF)
                    {
                    }
                    printf(ROJO "El nombre ingresado es demasiado largo.\n" REINICIAR_COLOR);
                    return;
                }
            }

            if (nombreNuevo[0] == '\0' || strcmp(nombreNuevo, "-") == 0)
            {
                printf(ROJO "Ingrese un nombre valido.\n" REINICIAR_COLOR);
                return;
            }
            strcpy(trabajadores[indiceTrabajador], nombreNuevo);
            printf(VERDE "Trabajador modificado correctamente.\n" REINICIAR_COLOR);
            break;
        }
        case 'C':
        case 'c':
        {
            int claveNueva;
            printf(AMARILLO "Ingrese la clave: " REINICIAR_COLOR);
            if (scanf("%d", &claveNueva) != 1)
            {
                while ((caracter = getchar()) != '\n' && caracter != EOF)
                {
                }
                printf(ROJO "No se pudo leer la clave.\n" REINICIAR_COLOR);
                return;
            }

            for (size_t i = 0; i < cantidadTrabajadores; i++)
            {
                if (i != (size_t)indiceTrabajador &&
                    strcmp(trabajadores[i], "-") != 0 &&
                    claves[i] == claveNueva)
                {
                    printf(ROJO "La clave ya esta registrada para otro trabajador.\n" REINICIAR_COLOR);
                    return;
                }
            }

            claves[indiceTrabajador] = claveNueva;
            printf(VERDE "Trabajador modificado correctamente.\n" REINICIAR_COLOR);
            break;
        }
        case 'S':
        case 's':
        {
            float salarioNuevo;
            printf(AMARILLO "Ingrese el salario: " REINICIAR_COLOR);
            if (scanf("%f", &salarioNuevo) != 1)
            {
                while ((caracter = getchar()) != '\n' && caracter != EOF)
                {
                }
                printf(ROJO "No se pudo leer el salario.\n" REINICIAR_COLOR);
                return;
            }
            salarios[indiceTrabajador] = salarioNuevo;
            printf(VERDE "Trabajador modificado correctamente.\n" REINICIAR_COLOR);
            break;
        }
        default:
            printf(ROJO "Opcion de modificacion no valida.\n" REINICIAR_COLOR);
            break;
        }
    }
    else
        printf(ROJO "Opcion de control no valida.\n" REINICIAR_COLOR);
}

void mostrarMenu(void)
{
    printf(AMARILLO "\n--------------------------\n");
    printf("A) Mostrar Trabajadores\n");
    printf("B) Buscar un Registro\n");
    printf("C) Insertar nuevo Registro\n");
    printf("D) Eliminar un Registro\n");
    printf("E) Modificar un Registro\n");
    printf("F) Salir\n");
    printf("--------------------------\n" REINICIAR_COLOR);
}

int main(void)
{
    // acentos
    // setlocale(LC_ALL, ""); // para MAC o VS
    // SetConsoleOutputCP(65001); // para embarcadero

    // declaracion para random
    srand((unsigned int)time(NULL));

    char opcionMenu;

    // lista de nombres posibles
    const char nombres[][30] = {"Axel", "Diego", "Rubas", "Dante", "Omar", "Dafne", "Beatriz", "Lucía", "Sofía", "Paula", "Daniela", "Carla", "Lucas", "Pablo", "Leonardo", "Manuel", "Adrián", "Claudia", "Valeria", "Yaretzy"};

    // lista de apellidos posibles
    const char apellidos[][30] = {"Gonzalez", "Martinez", "Gimenez", "Duarte", "Herrera", "Cabrera", "Macias", "Torres", "Muñoz", "Diaz", "Perez", "Fuentes", "Vega", "Silva", "Márquez", "Sanchez", "Ortiz", "Campos", "Espinoza", "Gutiérrez", "Mares", "Arechar"};

    // declaracion de arreglos principales
    char trabajadores[10][70];
    int claves[10];
    float salarios[10];
    int trabajador;

    if (generarTrabajador(nombres, sizeof(nombres) / sizeof(nombres[0]), apellidos, sizeof(apellidos) / sizeof(apellidos[0]), trabajadores, claves, salarios) != 0)
        return 1;

    LIMPIAR_PANTALLA;
    gotoxy(1, 2);
    do
    {
        printf(CYAN "--CONTROL DEL SISTEMA--" REINICIAR_COLOR);
        mostrarMenu();
        printf(AMARILLO "\nIngrese una opcion: " REINICIAR_COLOR);
        scanf(" %c", &opcionMenu);
        switch (opcionMenu)
        {
        case 'A':
        case 'a':
        {
            for (size_t i = 0; i < 10; i++)
            {
                printf(VERDE "\nTrabajador %zu: " AZUL "%s\n", i + 1, trabajadores[i]);
                printf(NARANJA "Salario: " AZUL "$%.2f\n", salarios[i]);
                printf(NARANJA "Clave / ID: " AZUL "%d\n" REINICIAR_COLOR, claves[i]);
            }
            break;
        }
        case 'B':
        case 'b':
        {
            buscarRegistro(trabajadores, claves, salarios, 10);
            break;
        }
        case 'C':
        case 'c':
        {
            trabajador = -1;
            for (size_t i = 0; i < 10; i++)
            {
                if (strcmp(trabajadores[i], "-") == 0)
                {
                    trabajador = (int)i;
                    break;
                }
            }
            if (trabajador == -1)
            {
                printf(ROJO "No se puede agregar un trabajador: todos los espacios estan ocupados.\n" REINICIAR_COLOR);
            }
            else
            {
                controlTrabajador(trabajadores, claves, salarios, 10, trabajador, opcionMenu);
            }
            break;
        }
        case 'D':
        case 'd':
        {
            trabajador = buscarRegistro(trabajadores, claves, salarios, 10);
            controlTrabajador(trabajadores, claves, salarios, 10, trabajador, opcionMenu);
            break;
        }
        case 'E':
        case 'e':
        {
            trabajador = buscarRegistro(trabajadores, claves, salarios, 10);
            controlTrabajador(trabajadores, claves, salarios, 10, trabajador, opcionMenu);
            break;
        }
        case 'F':
        case 'f':
        {
            printf(VERDE "Has salido del programa" REINICIAR_COLOR);
            break;
        }
        default:
            break;
        }
    } while (opcionMenu != 'f' && opcionMenu != 'F');

    return 0;
}

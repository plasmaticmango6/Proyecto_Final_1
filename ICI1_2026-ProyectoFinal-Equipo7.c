/*
nombre del proyecto: Proyecto final Menu de control de trabajadores
objetivo:
 crear un menu para administrar a los trabajadores de una empresa
número de equipo:
 XX (sustituir por el número de su equipo)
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
 Diciembre de 2026
periodo escolar:
 Agosto - Diciembre 2026
*/

/*
LEYENDA DE CAMBIOS (puede borrarse antes de entregar):
 // NUEVO:     función o bloque que no existía en la versión anterior
 // CORREGIDO: código que ya existía y se modificó
 // APORTADO:  elemento tomado de la versión del compañero (AXEL)
Los comentarios sin etiqueta son explicaciones generales.
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>  // APORTADO: necesario para tolower (compararSinMayusculas)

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

// capacidad maxima de trabajadores
#define TOTAL_TRABAJADORES 10

// mueve el cursor a la columna x y la fila y de la pantalla
void gotoxy(int x, int y)
{
    if (x < 1 || y < 1)
        return;

    printf("\033[%d;%dH", y, x);
}

// APORTADO: compara dos cadenas ignorando mayusculas/minusculas.
// Esta version no usa punteros (recorre con indices a[i], b[i]).
// Regresa 1 si son iguales, 0 si no.
int compararSinMayusculas(const char a[], const char b[])
{
    size_t i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i]))
            return 0;
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

// descarta lo que haya quedado escrito en el teclado hasta el salto de linea
// (se usa despues de cada scanf para que no queden caracteres sobrantes)
void limpiarBuffer(void)
{
    int caracter;
    while ((caracter = getchar()) != '\n' && caracter != EOF)
    {
    }
}

// lee una sola letra (opcion de menu) y limpia el resto de la linea.
// Regresa '\0' si no se pudo leer
char leerOpcion(void)
{
    char opcion;
    if (scanf(" %c", &opcion) != 1)
        return '\0';

    limpiarBuffer();
    return opcion;
}

// lee una clave y valida que sea un entero de cuatro digitos (1000 a 9999).
// Regresa -1 si el dato no es valido (ya muestra el mensaje de error)
int leerClave(void)
{
    int clave;
    if (scanf("%d", &clave) != 1)
    {
        limpiarBuffer();
        printf(ROJO "La clave debe ser un numero entero.\n" REINICIAR_COLOR);
        return -1;
    }
    limpiarBuffer();

    if (clave < 1000 || clave > 9999)
    {
        printf(ROJO "La clave debe tener exactamente cuatro digitos (1000 a 9999).\n" REINICIAR_COLOR);
        return -1;
    }

    return clave;
}

// lee un salario y valida que sea un numero mayor a cero.
// Regresa -1 si el dato no es valido (ya muestra el mensaje de error)
float leerSalario(void)
{
    float salario;
    if (scanf("%f", &salario) != 1)
    {
        limpiarBuffer();
        printf(ROJO "El salario debe ser un numero.\n" REINICIAR_COLOR);
        return -1.0f;
    }
    limpiarBuffer();

    if (!(salario > 0.0f))
    {
        printf(ROJO "El salario debe ser mayor a cero.\n" REINICIAR_COLOR);
        return -1.0f;
    }

    return salario;
}

// lee un nombre completo con fgets y lo valida (no vacio, no "-", no demasiado largo).
// Esta logica estaba repetida al insertar y al modificar; ahora esta en una sola funcion.
// Regresa 1 si el nombre es valido y 0 si no (ya muestra el mensaje de error)
int leerNombre(char destino[], size_t capacidad)
{
    if (fgets(destino, (int)capacidad, stdin) == NULL)
    {
        printf(ROJO "No se pudo leer el nombre.\n" REINICIAR_COLOR);
        return 0;
    }

    size_t longitudNombre = strcspn(destino, "\n");
    if (destino[longitudNombre] == '\n')
    {
        destino[longitudNombre] = '\0';
    }
    else
    {
        int caracterSiguiente = getchar();
        if (caracterSiguiente != '\n' && caracterSiguiente != EOF)
        {
            limpiarBuffer();
            printf(ROJO "El nombre ingresado es demasiado largo.\n" REINICIAR_COLOR);
            return 0;
        }
    }

    if (destino[0] == '\0' || strcmp(destino, "-") == 0)
    {
        printf(ROJO "Ingrese un nombre valido.\n" REINICIAR_COLOR);
        return 0;
    }

    return 1;
}

// revisa si la clave ya la tiene otro trabajador.
// Se ignoran los espacios eliminados ("-") y la posicion indiceIgnorado
// (sirve al modificar, para no compararse contra si mismo; usar -1 si no aplica)
int claveRepetida(const int claves[], const char trabajadores[][70], size_t cantidadTrabajadores, int clave, int indiceIgnorado)
{
    for (size_t i = 0; i < cantidadTrabajadores; i++)
    {
        if ((int)i != indiceIgnorado && strcmp(trabajadores[i], "-") != 0 && claves[i] == clave)
            return 1;
    }

    return 0;
}

// revisa si el nombre ya lo tiene otro trabajador (misma idea que claveRepetida).
// CORREGIDO: ahora usa compararSinMayusculas (aportado por AXEL), así que
// "Axel Macias" y "axel macias" se consideran el mismo nombre y no se permite
// registrar los dos.
int nombreRepetido(const char trabajadores[][70], size_t cantidadTrabajadores, const char nombre[], int indiceIgnorado)
{
    for (size_t i = 0; i < cantidadTrabajadores; i++)
    {
        if ((int)i != indiceIgnorado &&
            strcmp(trabajadores[i], "-") != 0 &&
            compararSinMayusculas(trabajadores[i], nombre))
            return 1;
    }

    return 0;
}

// arma un nombre completo aleatorio: un nombre y dos apellidos de las listas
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

// llena los tres arreglos paralelos con los trabajadores iniciales (nombre, salario y clave)
int generarTrabajador(const char nombres[][30], size_t cantidadNombres, const char apellidos[][30], size_t cantidadApellidos, char trabajadores[][70], int claves[], float salarios[])
{
    for (size_t i = 0; i < TOTAL_TRABAJADORES; i++)
    {
        // el nombre se vuelve a generar mientras ya exista uno igual
        do
        {
            if (!generarNombre(trabajadores[i], sizeof(trabajadores[i]), nombres, cantidadNombres, apellidos, cantidadApellidos))
            {
                fprintf(stderr, ROJO "No se pudo generar el nombre del trabajador.\n" REINICIAR_COLOR);
                return 1;
            }
        } while (nombreRepetido(trabajadores, i, trabajadores[i], -1));

        salarios[i] = (float)(rand() % 15000 + 5000);

        // la clave (4 digitos) se vuelve a generar mientras ya exista una igual
        int claveGenerada;
        do
        {
            claveGenerada = rand() % 9000 + 1000;
        } while (claveRepetida(claves, trabajadores, i, claveGenerada, -1));
        claves[i] = claveGenerada;
    }

    return 0;
}

// muestra los datos de un solo trabajador (el de la posicion indicada)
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

// muestra todos los trabajadores registrados (opcion A del menu).
// si no hay ninguno, lo avisa
void mostrarTrabajadores(const char trabajadores[][70], const int claves[], const float salarios[], size_t cantidadTrabajadores)
{
    size_t registrados = 0;

    for (size_t i = 0; i < cantidadTrabajadores; i++)
    {
        if (strcmp(trabajadores[i], "-") != 0)
        {
            printf(VERDE "\nTrabajador %zu: " AZUL "%s\n", i + 1, trabajadores[i]);
            printf(NARANJA "Salario: " AZUL "$%.2f\n", salarios[i]);
            printf(NARANJA "Clave / ID: " AZUL "%d\n" REINICIAR_COLOR, claves[i]);
            registrados++;
        }
    }

    if (registrados == 0)
    {
        printf(ROJO "No hay trabajadores registrados.\n" REINICIAR_COLOR);
    }
}

// busca un trabajador por nombre o por clave. Regresa su posicion, o -1 si no se encontro
// no habia coincidencias. Ahora hace un solo intento y avisa el resultado
int buscarRegistro(const char trabajadores[][70], const int claves[], const float salarios[], size_t cantidadTrabajadores)
{
    int trabajadorSeleccionado = -1;
    printf(CYAN "\n--Búsqueda de trabajador--\n" REINICIAR_COLOR);
    printf(AMARILLO "¿Buscar por nombre (N) o por clave (C)?: " REINICIAR_COLOR);
    char tipoBusqueda = leerOpcion();

    if (tipoBusqueda == 'N' || tipoBusqueda == 'n')
    {
        char nombreBuscado[70];
        printf(AMARILLO "Ingrese el nombre completo: " REINICIAR_COLOR);

        if (!leerNombre(nombreBuscado, sizeof(nombreBuscado)))
            return -1;

        for (size_t i = 0; i < cantidadTrabajadores; i++)
        {
            if (strcmp(trabajadores[i], "-") != 0 && strcmp(trabajadores[i], nombreBuscado) == 0)
            {
                trabajadorSeleccionado = (int)i;
                break;
            }
        }
    }
    else if (tipoBusqueda == 'C' || tipoBusqueda == 'c')
    {
        printf(AMARILLO "Ingrese la clave: " REINICIAR_COLOR);
        // la lectura de la clave ahora usa leerClave (valida los 4 digitos)
        int claveBuscada = leerClave();
        if (claveBuscada == -1)
            return -1;

        for (size_t i = 0; i < cantidadTrabajadores; i++)
        {
            if (strcmp(trabajadores[i], "-") != 0 && claves[i] == claveBuscada)
            {
                trabajadorSeleccionado = (int)i;
                break;
            }
        }
    }
    else
    {
        printf(ROJO "Opcion de busqueda no valida.\n" REINICIAR_COLOR);
        return -1;
    }

    // si no se encontro, se avisa y se regresa -1
    if (trabajadorSeleccionado == -1)
    {
        printf(ROJO "No se encontro ningun trabajador con ese dato.\n" REINICIAR_COLOR);
        return -1;
    }

    mostrarUnTrabajador(trabajadores, claves, salarios, cantidadTrabajadores, (size_t)trabajadorSeleccionado);
    return trabajadorSeleccionado;
}

// opMenu indica la operacion: C = crear (insertar), D = eliminar, E = modificar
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

        char nombreNuevo[70];
        printf(AMARILLO "Ingrese el nombre completo: " REINICIAR_COLOR);

        if (!leerNombre(nombreNuevo, sizeof(nombreNuevo)))
            return;

        // no se permiten nombres repetidos (comparacion insensible a mayusculas)
        if (nombreRepetido(trabajadores, cantidadTrabajadores, nombreNuevo, -1))
        {
            printf(ROJO "Ya existe un trabajador con ese nombre.\n" REINICIAR_COLOR);
            return;
        }

        printf(AMARILLO "Ingrese la clave (4 digitos): " REINICIAR_COLOR);
        // leerClave valida que la clave tenga cuatro digitos
        int claveNueva = leerClave();
        if (claveNueva == -1)
            return;

        // no se permiten claves repetidas al insertar
        if (claveRepetida(claves, trabajadores, cantidadTrabajadores, claveNueva, -1))
        {
            printf(ROJO "La clave ya esta registrada para otro trabajador.\n" REINICIAR_COLOR);
            return;
        }

        printf(AMARILLO "Ingrese el salario: " REINICIAR_COLOR);
        // leerSalario valida que el salario sea mayor a cero
        float salarioNuevo = leerSalario();
        if (salarioNuevo < 0)
            return;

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

        // el espacio se marca como libre en los tres arreglos a la vez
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
        printf(AMARILLO "\n¿ Que desea modificar ?\nNombre (N)\nClave(C)\nSalario(S)\nOpcion: " REINICIAR_COLOR);
        char mod = leerOpcion();

        // modificacionRealizada: cada caso que falla ya termina la funcion con return
        switch (mod)
        {
        case 'N':
        case 'n':
        {
            char nombreNuevo[70];
            printf(AMARILLO "Ingrese el nuevo nombre: " REINICIAR_COLOR);
            if (!leerNombre(nombreNuevo, sizeof(nombreNuevo)))
                return;

            // no se permite un nombre que ya tenga otro trabajador
            // (comparacion insensible a mayusculas)
            if (nombreRepetido(trabajadores, cantidadTrabajadores, nombreNuevo, indiceTrabajador))
            {
                printf(ROJO "Ya existe un trabajador con ese nombre.\n" REINICIAR_COLOR);
                return;
            }

            strcpy(trabajadores[indiceTrabajador], nombreNuevo);
            break;
        }
        case 'C':
        case 'c':
        {
            printf(AMARILLO "Ingrese la clave (4 digitos): " REINICIAR_COLOR);
            // leerClave valida que la clave tenga cuatro digitos
            int claveNueva = leerClave();
            if (claveNueva == -1)
                return;

            if (claveRepetida(claves, trabajadores, cantidadTrabajadores, claveNueva, indiceTrabajador))
            {
                printf(ROJO "La clave ya esta registrada para otro trabajador.\n" REINICIAR_COLOR);
                return;
            }

            claves[indiceTrabajador] = claveNueva;
            break;
        }
        case 'S':
        case 's':
        {
            printf(AMARILLO "Ingrese el salario: " REINICIAR_COLOR);
            // leerSalario valida que el salario sea mayor a cero
            float salarioNuevo = leerSalario();
            if (salarioNuevo < 0)
                return;

            salarios[indiceTrabajador] = salarioNuevo;
            break;
        }
        default:
            printf(ROJO "Opcion de modificacion no valida.\n" REINICIAR_COLOR);
            return;
        }

        printf(VERDE "Trabajador modificado correctamente.\n" REINICIAR_COLOR);
    }
    else
        printf(ROJO "Opcion de control no valida.\n" REINICIAR_COLOR);
}

// imprime las opciones del menu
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

    // declaracion de arreglos principales (paralelos: la misma posicion es el mismo trabajador)
    // el tamaño ahora usa la constante TOTAL_TRABAJADORES
    char trabajadores[TOTAL_TRABAJADORES][70];
    int claves[TOTAL_TRABAJADORES];
    float salarios[TOTAL_TRABAJADORES];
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

        // la opcion se lee con leerOpcion; si no se puede leer (por ejemplo,
        // se cerro la entrada) el programa termina en lugar de quedarse en un ciclo infinito
        opcionMenu = leerOpcion();
        if (opcionMenu == '\0')
            opcionMenu = 'F';

        switch (opcionMenu)
        {
        case 'A':
        case 'a':
        {
            mostrarTrabajadores(trabajadores, claves, salarios, TOTAL_TRABAJADORES);
            break;
        }
        case 'B':
        case 'b':
        {
            buscarRegistro(trabajadores, claves, salarios, TOTAL_TRABAJADORES);
            break;
        }
        case 'C':
        case 'c':
        {
            // se busca el primer espacio libre (marcado con "-")
            trabajador = -1;
            for (size_t i = 0; i < TOTAL_TRABAJADORES; i++)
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
                controlTrabajador(trabajadores, claves, salarios, TOTAL_TRABAJADORES, trabajador, opcionMenu);
            }
            break;
        }
        case 'D':
        case 'd':
        {
            trabajador = buscarRegistro(trabajadores, claves, salarios, TOTAL_TRABAJADORES);
            // solo se elimina si la busqueda encontro al trabajador
            // (buscarRegistro ya mostro el mensaje de error en caso contrario)
            if (trabajador != -1)
                controlTrabajador(trabajadores, claves, salarios, TOTAL_TRABAJADORES, trabajador, opcionMenu);
            break;
        }
        case 'E':
        case 'e':
        {
            trabajador = buscarRegistro(trabajadores, claves, salarios, TOTAL_TRABAJADORES);
            // solo se modifica si la busqueda encontro al trabajador
            if (trabajador != -1)
                controlTrabajador(trabajadores, claves, salarios, TOTAL_TRABAJADORES, trabajador, opcionMenu);
            break;
        }
        case 'F':
        case 'f':
        {
            // salto de linea al final del mensaje
            printf(VERDE "Has salido del programa\n" REINICIAR_COLOR);
            break;
        }
        default:
            printf(ROJO "Opcion no valida. Elija una letra de la A a la F.\n" REINICIAR_COLOR);
            break;
        }
    } while (opcionMenu != 'f' && opcionMenu != 'F');

    return 0;
}

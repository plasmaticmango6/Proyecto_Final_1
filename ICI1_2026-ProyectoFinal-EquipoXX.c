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
#include <ctype.h>
#include <string.h>

// el locale y el windows es para los acentos, depende de en que sistema operativo esten usando usen locale o windows
#include <locale.h>
// #include <windows.h>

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
            fprintf(stderr, "No se pudo generar el nombre del trabajador.\n");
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
        printf("La posicion del trabajador no es valida.\n");
        return;
    }

    printf("\nTrabajador: %s\n", trabajadores[posicionTrabajador]);
    printf("Salario: $%.2f\n", salarios[posicionTrabajador]);
    printf("Clave / ID: %d\n", claves[posicionTrabajador]);
}

int buscarRegistro(const char trabajadores[][70], const int claves[], const float salarios[], size_t cantidadTrabajadores)
{
    char tipoBusqueda;
    int trabajadorSeleccionado = -1;
    printf("\n--Búsqueda de trabajador--\n");
    printf("Buscar por nombre (N) o por clave (C): ");
    if (scanf(" %c", &tipoBusqueda) != 1)
    {
        printf("No se pudo leer el tipo de busqueda.\n");
        return -1;
    }

    int caracter;
    while ((caracter = getchar()) != '\n' && caracter != EOF)
    {
    }

    size_t coincidencias = 0;
    if (tipoBusqueda == 'N' || tipoBusqueda == 'n')
    {
        char nombreBuscado[70];
        printf("Ingrese el nombre completo: ");
        if (fgets(nombreBuscado, sizeof(nombreBuscado), stdin) == NULL)
        {
            printf("No se pudo leer el nombre.\n");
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
        printf("Ingrese la clave: ");
        if (scanf("%d", &claveBuscada) != 1)
        {
            printf("No se pudo leer la clave.\n");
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
        printf("Opcion de busqueda no valida.\n");
        return -1;
    }

    if (coincidencias == 0)
    {
        printf("No se encontro ningun trabajador con ese dato.\n");
    }
    return trabajadorSeleccionado;
}

void controlTrabajador(char trabajadores[][70], int claves[], float salarios[], size_t cantidadTrabajadores, int indiceTrabajador, char opMenu)
{
    if (opMenu == 'C' || opMenu == 'c')
    {
        if (indiceTrabajador < 0 || (size_t)indiceTrabajador >= cantidadTrabajadores)
        {
            printf("La posicion disponible no es valida.\n");
            return;
        }

        printf("\n--Insertar un nuevo trabajador--\n");
        int caracter;
        while ((caracter = getchar()) != '\n' && caracter != EOF)
        {
        }

        char nombreNuevo[70];
        printf("Ingrese el nombre completo: ");
        if (fgets(nombreNuevo, sizeof(nombreNuevo), stdin) == NULL)
        {
            printf("No se pudo leer el nombre.\n");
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
                printf("El nombre ingresado es demasiado largo.\n");
                return;
            }
        }

        if (nombreNuevo[0] == '\0' || strcmp(nombreNuevo, "-") == 0)
        {
            printf("Ingrese un nombre valido.\n");
            return;
        }

        int claveNueva;
        printf("Ingrese la clave: ");
        if (scanf("%d", &claveNueva) != 1)
        {
            while ((caracter = getchar()) != '\n' && caracter != EOF)
            {
            }
            printf("No se pudo leer la clave.\n");
            return;
        }

        float salarioNuevo;
        printf("Ingrese el salario: ");
        if (scanf("%f", &salarioNuevo) != 1)
        {
            while ((caracter = getchar()) != '\n' && caracter != EOF)
            {
            }
            printf("No se pudo leer el salario.\n");
            return;
        }

        strcpy(trabajadores[indiceTrabajador], nombreNuevo);
        claves[indiceTrabajador] = claveNueva;
        salarios[indiceTrabajador] = salarioNuevo;

        printf("Trabajador agregado correctamente.\n");
    }
    else if (opMenu == 'D' || opMenu == 'd')
    {
        if (indiceTrabajador < 0 || (size_t)indiceTrabajador >= cantidadTrabajadores || strcmp(trabajadores[indiceTrabajador], "-") == 0)
        {
            printf("No se selecciono un trabajador valido para eliminar.\n");
            return;
        }

        trabajadores[indiceTrabajador][0] = '-';
        trabajadores[indiceTrabajador][1] = '\0';
        claves[indiceTrabajador] = 0;
        salarios[indiceTrabajador] = 0.0f;
        printf("\n--Eliminar un trabajador--\n");
        printf("Trabajador eliminado correctamente.\n");
    }
    else if (opMenu == 'E' || opMenu == 'e')
    {
        if (indiceTrabajador < 0 || (size_t)indiceTrabajador >= cantidadTrabajadores ||
            strcmp(trabajadores[indiceTrabajador], "-") == 0)
        {
            printf("No se selecciono un trabajador valido para modificar.\n");
            return;
        }

        printf("\n--Modificar un trabajador--\n");
        int caracter;
        char mod;
        printf("\n¿ Que desea modificar ?\n");
        printf("Nombre (N)\nClave(C)\nSalario(S)");
        if (scanf(" %c", &mod) != 1)
        {
            printf("No se pudo leer la opcion de modificacion.\n");
            return;
        }

        int modificacionRealizada = 0;
        switch (mod)
        {
        case 'N':
        case 'n':
        {
            while ((caracter = getchar()) != '\n' && caracter != EOF)
            {
            }

            char nombreNuevo[70];
            printf("Ingrese el nuevo nombre: ");
            if (fgets(nombreNuevo, sizeof(nombreNuevo), stdin) == NULL)
            {
                printf("No se pudo leer el nombre.\n");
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
                    printf("El nombre ingresado es demasiado largo.\n");
                    return;
                }
            }

            if (nombreNuevo[0] == '\0' || strcmp(nombreNuevo, "-") == 0)
            {
                printf("Ingrese un nombre valido.\n");
                return;
            }
            strcpy(trabajadores[indiceTrabajador], nombreNuevo);
            modificacionRealizada = 1;
            break;
        }
        case 'C':
        case 'c':
        {
            int claveNueva;
            printf("Ingrese la clave: ");
            if (scanf("%d", &claveNueva) != 1)
            {
                while ((caracter = getchar()) != '\n' && caracter != EOF)
                {
                }
                printf("No se pudo leer la clave.\n");
                return;
            }
            claves[indiceTrabajador] = claveNueva;
            modificacionRealizada = 1;
            break;
        }
        case 'S':
        case 's':
        {
            float salarioNuevo;
            printf("Ingrese el salario: ");
            if (scanf("%f", &salarioNuevo) != 1)
            {
                while ((caracter = getchar()) != '\n' && caracter != EOF)
                {
                }
                printf("No se pudo leer el salario.\n");
                return;
            }
            salarios[indiceTrabajador] = salarioNuevo;
            modificacionRealizada = 1;
            break;
        }
        default:
            printf("Opcion de modificacion no valida.\n");
            return;
        }

        if (modificacionRealizada)
        {
            printf("Trabajador modificado correctamente.\n");
        }
    }
    else
        printf("Opcion de control no valida.\n");
}

void mostrarMenu()
{
    printf("\n--------------------------\n");
    printf("A) Mostrar Trabajadores\n");
    printf("B) Buscar un Registro\n");
    printf("C) Insertar nuevo Registro\n");
    printf("D) Eliminar un Registro\n");
    printf("E) Modificar un Registro\n");
    printf("F) Salir\n");
    printf("--------------------------\n");
}

int main()
{
    setlocale(LC_ALL, ""); // para MAC o VS
    // SetConsoleOutputCP(65001); // para embarcadero

    srand((unsigned int)time(NULL));

    char opcionMenu;

    const char nombres[][30] = {"Axel", "Diego", "Rubas", "Dante", "Omar", "Dafne", "Beatriz", "Lucía", "Sofía", "Paula", "Daniela", "Carla", "Lucas", "Pablo", "Leonardo", "Manuel", "Adrián", "Claudia", "Valeria", "Yaretzy"};

    const char apellidos[][30] = {"Gonzalez", "Martinez", "Gimenez", "Duarte", "Herrera", "Cabrera", "Macias", "Torres", "Muñoz", "Diaz", "Perez", "Fuentes", "Vega", "Silva", "Márquez", "Sanchez", "Ortiz", "Campos", "Espinoza", "Gutiérrez", "Mares", "Arechar"};

    char trabajadores[10][70];
    int claves[10];
    float salarios[10];
    int trabajador;

    if (generarTrabajador(nombres, sizeof(nombres) / sizeof(nombres[0]), apellidos, sizeof(apellidos) / sizeof(apellidos[0]), trabajadores, claves, salarios) != 0)
        return 1;

    printf("--CONTROL DEL SISTEMA--");
    do
    {
        mostrarMenu();
        printf("\nIngrese una opcion: ");
        scanf(" %c", &opcionMenu);
        switch (opcionMenu)
        {
        case 'A':
        case 'a':
        {
            for (size_t i = 0; i < 10; i++)
            {
                printf("\nTrabajador %zu: %s\n", i + 1, trabajadores[i]);
                printf("Salario: $%.2f\n", salarios[i]);
                printf("Clave / ID: %d\n", claves[i]);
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
                printf("No se puede agregar un trabajador: todos los espacios estan ocupados.\n");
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
            printf("Has salido del programa");
            break;
        }
        default:
            break;
        }
    } while (opcionMenu != 'f' && opcionMenu != 'F');

    return 0;
}

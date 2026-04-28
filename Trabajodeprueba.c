#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIBROS 50
#define MAX_ESTUDIANTES 50

// --------- STRUCTS ---------
struct libro{
    char titulo[60];
    char autor[60];
    char area[60];
    char nivelEducativo[50];
    int disponibilidad; // 0 prestado, 1 disponible
    int id;
    int estado; // 0 normal, 1 dañado, 2 perdido, 3 reparacion
    int vecesPrestado;
};

struct estudiante{
    char nombre[100];
    char apellido[100];
    char escuela[50];
    char grado[20];
    char grupo[20];
    int librosPrestados[3];
    int idEstudiante;
    int advertencias;
    int historial[50];
    int totalHistorial;
};

// --------- COLA (FIFO) ---------
struct nodoCola{
    int idEstudiante;
    int tipo; // 1 prestar, 2 devolver
    struct nodoCola* sig;
};

struct nodoCola* frente = NULL;
struct nodoCola* final = NULL;

// --------- PILA (LIFO) ---------
struct nodoPila{
    char descripcion[100];
    struct nodoPila* sig;
};

struct nodoPila* cima = NULL;

// --------- CATALOGO ---------
struct libro catalogo[MAX_LIBROS]={
    {"Cien anos de soledad","Garcia Marquez","Novela","Prepa",1,1,0,0},
    {"Don Quijote","Cervantes","Novela","Prepa",1,2,0,0},
    {"La Odisea","Homero","Epica","Prepa",1,3,0,0},
    {"El Principito","Saint-Exupery","Cuento","Secundaria",1,4,0,0},
    {"Moby Dick","Melville","Novela","Prepa",1,5,0,0},
    {"Un mundo feliz","Huxley","Literatura","Prepa",1,6,0,0},
    {"1984","Orwell","Literatura","Prepa",1,7,0,0},
    {"El arte de la guerra","Sun Tzu","Orientacion","Prepa",1,8,0,0},
    {"Breve historia del tiempo","Hawking","Ciencia","Prepa",1,9,0,0},
    {"El origen de las especies","Darwin","Ciencia","Prepa",1,10,0,0},
    {"Buyology","Lindstrom","Orientacion","Prepa",1,11,0,0},
    {"El poder del habito","Duhigg","Orientacion","Prepa",1,12,0,0},
    {"Clean Code","Robert Martin","Ciencia","Prepa",1,13,0,0},
    {"Estructuras en C","Drozdek","Ciencia","Prepa",1,14,0,0},
    {"La metamorfosis","Kafka","Literatura","Prepa",1,15,0,0},
    {"Dorian Gray","Wilde","Literatura","Prepa",1,16,0,0},
    {"Cumbres borrascosas","Bronte","Literatura","Prepa",1,17,0,0},
    {"Orgullo y prejuicio","Austen","Literatura","Prepa",1,18,0,0},
    {"C Programming","K&R","Ciencia","Prepa",1,19,0,0},
    {"Fahrenheit 451","Bradbury","Literatura","Prepa",1,20,0,0},
    {"Dracula","Stoker","Literatura","Prepa",1,21,0,0},
    {"Frankenstein","Shelley","Literatura","Prepa",1,22,0,0},
    {"La Iliada","Homero","Literatura","Prepa",1,23,0,0},
    {"Algoritmos","Cormen","Ciencia","Prepa",1,24,0,0},
    {"Python","Severance","Ciencia","Prepa",1,25,0,0},
    {"Java","Deitel","Ciencia","Prepa",1,26,0,0},
    {"Un mundo feliz","Huxley","Literatura","Prepa",1,27,0,0},
    {"1984","Orwell","Literatura","Prepa",1,28,0,0},
    {"C Programming","K&R","Ciencia","Prepa",1,29,0,0},
    {"Estructuras en C","Drozdek","Ciencia","Prepa",1,30,0,0}
};

int totalLibros = 30;

// --------- ESTUDIANTES ---------
struct estudiante estudiantes[MAX_ESTUDIANTES];
int totalEstudiantes = 0;

// --------- BUSCAR ESTUDIANTES ---------
int buscarEstudiante(int id){
    for(int i=0;i<totalEstudiantes;i++)
        if(estudiantes[i].idEstudiante==id) return i;
    return -1;
}

// --------- REGISTRAR ---------
void registrarEstudiante(){

    struct estudiante e;

    e.totalHistorial = 0;
    
    printf("\nIngresa la informacion del estudiante:\n");
    printf("Nombre: ");
    scanf(" %[^\n]", e.nombre);
    printf("Apellido: ");
    scanf(" %[^\n]", e.apellido);
    printf("Escuela: ");
    scanf(" %[^\n]", e.escuela);
    printf("Grado: ");
    scanf(" %[^\n]", e.grado);
    printf("Grupo: ");
    scanf(" %[^\n]", e.grupo);

    e.idEstudiante = totalEstudiantes+1;
    e.advertencias = 0;

    for(int i=0;i<3;i++) e.librosPrestados[i]=0;

    estudiantes[totalEstudiantes++] = e;

    printf("\nEstudiante registrado con ID: %d\n", e.idEstudiante);
}

// --------- MOSTRAR CATALOGO ---------
void mostrarCatalogo(){

    printf("\n=== CATALOGO DE LIBROS ===\n");
     
    for(int i=0;i<totalLibros;i++){
        printf("\nLibro %d:\n", i+1);
        printf("Titulo: %s\n", catalogo[i].titulo);
        printf("Autor: %s\n", catalogo[i].autor);
        printf("Area: %s\n", catalogo[i].area);
        printf("Nivel: %s\n", catalogo[i].nivelEducativo);
        printf("ID: %d\n", catalogo[i].id);
        printf("Disponibilidad: %s\n", catalogo[i].disponibilidad ? "Disponible":"No disponible");
        printf("Estado: ");
        switch(catalogo[i].estado){
            case 0: printf("Normal\n"); break;
            case 1: printf("Dañado\n"); break;
            case 2: printf("Perdido\n"); break;
            case 3: printf("Reparacion\n"); break;
        }

        printf("Veces prestado: %d\n", catalogo[i].vecesPrestado);
    }
}

// --------- AGREGAR LIBRO ---------
void agregarLibro(){

    if(totalLibros>=MAX_LIBROS){
        printf("La biblioteca está llena\n");
        return;
    }

    struct libro l;

    printf("Ingresa el titulo: ");
    scanf(" %[^\n]", l.titulo);
    printf("Ingresa el autor: ");
    scanf(" %[^\n]", l.autor);
    printf("Ingresa el area: ");
    scanf(" %[^\n]", l.area);
    printf("Ingresa el nivel educativo: ");
    scanf(" %[^\n]", l.nivelEducativo);

    l.disponibilidad=1;
    l.estado=0;
    l.id = totalLibros+1;
    l.vecesPrestado = 0;

    catalogo[totalLibros++] = l;

    printf("Libro agregado ID %d\n", l.id);
}

// --------- COLA ---------
void encolar(int id, int tipo){

    int pos = buscarEstudiante(id);

    if(pos==-1){
        printf("Aun no hay estudiantes registrados\n");
        return;
    }

    if(tipo==1 && estudiantes[pos].advertencias>=3){
        printf("Bloqueado\n");
        return;
    }

    struct nodoCola* nuevo = malloc(sizeof(struct nodoCola));
    nuevo->idEstudiante=id;
    nuevo->tipo=tipo;
    nuevo->sig=NULL;

    if(final==NULL){
        frente=final=nuevo;
    }else{
        final->sig=nuevo;
        final=nuevo;
    }

    printf("Solicitud agregada, espere a ser atendido\n");
}

// --------- PILA ---------
void pushIncidencia(char texto[]){

    struct nodoPila* nuevo = malloc(sizeof(struct nodoPila));
    strcpy(nuevo->descripcion,texto);

    nuevo->sig=cima;
    cima=nuevo;
}

void popIncidencia(){

    if(cima==NULL){
        printf("\nNo hay incidencias pendientes\n");
        return;
    }

    struct nodoPila* temp=cima;
    printf("Resolviendo: %s\n", temp->descripcion);

    cima=cima->sig;
    free(temp);

    printf("\nIncidencia resuelta correctamente\n");
}

// --------- PRESTAR ---------
void prestarLibro(int id){

    int pos = buscarEstudiante(id);

    if(pos==-1){
        printf("Aun no hay estudiantes registrados\n");
        return;
    }

    if(estudiantes[pos].advertencias>=3){
        printf("El estudiante esta bloqueado\n");
        return;
    }

    int count=0;
    for(int i=0;i<3;i++)
        if(estudiantes[pos].librosPrestados[i]!=0) count++;

    if(count>=3){
        printf("El estudiante ya tiene el maximo de 3 libros\n");
        return;
    }

    int idLibro;
    printf("Ingresa el ID del libro: ");
    scanf("%d",&idLibro);

    for(int i=0;i<totalLibros;i++){
        if(catalogo[i].id==idLibro){

            if(catalogo[i].disponibilidad==0){
                printf("El libro no esta disponible\n");
                return;
            }

            for(int j=0;j<3;j++){
                if(estudiantes[pos].librosPrestados[j]==0){

                    estudiantes[pos].librosPrestados[j]=idLibro;
                    catalogo[i].disponibilidad=0;

                    catalogo[i].vecesPrestado++;

                    estudiantes[pos].historial[estudiantes[pos].totalHistorial++] = idLibro;

                    printf("Libro prestado correctamente\n");
                    return;
                }
            }
        }
    }
}

// --------- DEVOLVER ---------
void devolverLibro(int id){

    int pos = buscarEstudiante(id);

    if(pos==-1){
        printf("Aun no hay estudiantes registrados\n");
        return;
    }

    int idLibro;
    printf("Ingresa el ID del libro: ");
    scanf("%d",&idLibro);

    for(int i=0;i<3;i++){

        if(estudiantes[pos].librosPrestados[i]==idLibro){

            estudiantes[pos].librosPrestados[i]=0;

            for(int j=0;j<totalLibros;j++){

                if(catalogo[j].id==idLibro){

                    int opc;
                    printf("Opciones de estado del libro:\n");
                    printf("1.Bien\n");
                    printf("2.Daniado\n");
                    printf("3.Perdido\n");
                    printf("4.Reparacion\n");
                    printf("Elige una opcion: ");
                    scanf("%d",&opc);

                if(opc==2 || opc==3){
                if(estudiantes[pos].advertencias<3){
        estudiantes[pos].advertencias++;
    }
    
    // ¡Aquí agregamos el registro de la incidencia para la pila!
                if(opc==2){
        pushIncidencia("Libro reportado como daniado");
    } else if(opc==3){
        pushIncidencia("Libro reportado como perdido");
    }
}
if(opc==4){
    pushIncidencia("Libro en reparacion / mal fotocopiado");
}

                    catalogo[j].disponibilidad=1;

                    if(estudiantes[pos].advertencias>=3)
                        printf("BLOQUEADO\n");
                }
            }

            printf("Libro devuelto correctamente\n");
            return;
        }
    }
}

// --------- ATENDER ---------
void atender(){

    if(frente==NULL){
        printf("No hay estudiantes en la fila\n");
        return;
    }

    struct nodoCola* temp = frente;

    if(temp->tipo==1){
        prestarLibro(temp->idEstudiante);
    } else {
        devolverLibro(temp->idEstudiante);
    }

    frente = frente->sig;

    if(frente==NULL){
        final=NULL;
    }

    free(temp);
}

// --------- MOSTRAR LAS INCIDENCIAS ---------
void mostrarIncidencias(){

    struct nodoPila* aux = cima;

    if(aux==NULL){
        printf("\nNo hay incidencias registradas\n");
        return;
    }

    printf("\n=== INCIDENCIAS ===\n");

    while(aux!=NULL){
        printf("%s\n", aux->descripcion);
        aux=aux->sig;
    }
}

// --------- BUSCAR POR NOMBRE ---------
int buscarPorNombre(char nombre[]){

    for(int i=0;i<totalEstudiantes;i++){
        if(strcmp(estudiantes[i].nombre,nombre)==0){
            return i;
        }
    }

    return -1;
}

// --------- BUSCAR POR APELLIDO ---------
int buscarPorApellido(char apellido[]){

    for(int i=0;i<totalEstudiantes;i++){
        if(strcmp(estudiantes[i].apellido,apellido)==0){
            return i;
        }
    }

    return -1;
}

// --------- BUSCAR ESTUDIANTE POR ESCUELA ---------
int seleccionarPorEscuela(){

    char escuela[50];
    printf("Ingresa el nombre de la escuela: ");
    scanf(" %[^\n]", escuela);

    int encontrados[50];
    int count = 0;

    for(int i=0;i<totalEstudiantes;i++){
        if(strcmp(estudiantes[i].escuela,escuela)==0){

            printf("\nID: %d - %s %s",
            estudiantes[i].idEstudiante,
            estudiantes[i].nombre,
            estudiantes[i].apellido);

            encontrados[count++] = i;
        }
    }

    if(count==0){
        printf("\nNo hay estudiantes de esa escuela\n");
        return -1;
    }

    int idElegido;
    printf("\nSelecciona el ID del estudiante: ");
    scanf("%d",&idElegido);

    for(int i=0;i<count;i++){
        if(estudiantes[encontrados[i]].idEstudiante == idElegido){
            return encontrados[i];
        }
    }

    printf("ID invalido\n");
    return -1;
}

// --------- MOSTRAR HISTORIAL DE ESTUDIANTE ---------
void mostrarHistorial(int pos){

    printf("\nEstudiante: %s %s\n",
    estudiantes[pos].nombre,
    estudiantes[pos].apellido);

    printf("Escuela: %s\n", estudiantes[pos].escuela);
    printf("Grado: %s Grupo: %s\n",
    estudiantes[pos].grado,
    estudiantes[pos].grupo);

    printf("\nHistorial:\n");

    if(estudiantes[pos].totalHistorial==0){
        printf("Sin historial\n");
        return;
    }

    for(int i=0;i<estudiantes[pos].totalHistorial;i++){

        int idLibro = estudiantes[pos].historial[i];

        for(int j=0;j<totalLibros;j++){
            if(catalogo[j].id == idLibro){
                printf("ID %d - %s\n",
                idLibro,
                catalogo[j].titulo);
                break;
            }
        }
    }
}

// --------- BUSCAR Y MOSTRAR HISTORIAL ---------
void buscarYMostrarHistorial(){

    int opcion;
    int pos = -1;

    printf("\n=== MENU DE BUSQUEDA DE ESTUDIANTE ===\n");
    printf("1. Buscar por ID\n");
    printf("2. Buscar por nombre\n");
    printf("3. Buscar por apellido\n");
    printf("4. Buscar por escuela\n");
    printf("Selecciona una opcion: ");
    scanf("%d",&opcion);

    switch(opcion){

        case 1:{
            int id;
            printf("ID: ");
            scanf("%d",&id);
            pos = buscarEstudiante(id);
            break;
        }

        case 2:{
            char nombre[100];
            printf("Nombre: ");
            scanf(" %[^\n]", nombre);
            pos = buscarPorNombre(nombre);
            break;
        }

        case 3:{
            char apellido[100];
            printf("Apellido: ");
            scanf(" %[^\n]", apellido);
            pos = buscarPorApellido(apellido);
            break;
        }

        case 4:{
            pos = seleccionarPorEscuela();
            break;
        }

        default:
            printf("Opcion invalida\n");
            return;
    }

    if(pos==-1){
        printf("No se encontro al estudiante, por favor intente de nuevo\n");
        return;
    }

    mostrarHistorial(pos);
}

// --------- TOP 3 LIBROS MAS PRESTADOS ---------
void top3(){

    struct libro copia[MAX_LIBROS];

    for(int i=0;i<totalLibros;i++)
        copia[i]=catalogo[i];

    for(int i=0;i<totalLibros-1;i++){
        for(int j=0;j<totalLibros-1-i;j++){
            if(copia[j].vecesPrestado < copia[j+1].vecesPrestado){

                struct libro temp = copia[j];
                copia[j]=copia[j+1];
                copia[j+1]=temp;
            }
        }
    }

    printf("\n=== TOP 3 LIBROS ===\n");

    for(int i=0;i<3 && i<totalLibros;i++){
        printf("\n%d. %s (%d prestamos)\n",
        i+1,
        copia[i].titulo,
        copia[i].vecesPrestado);
    }
}

// --------- MAIN ---------
int main(){

    int op,id;

    do{
        printf("\n=== Bienvenido a la biblioteca movil ===\n");
        printf("1. Mostrar catalogo\n");
        printf("2. Registrar estudiantes\n");
        printf("3. Pedir prestado libros\n");
        printf("4. Devolver libros\n");
        printf("5. Atender estudiantes\n");
        printf("6. Dar de alta libros\n");
        printf("7. Resolver incidencias\n");
        printf("8. Mostrar incidencias\n");
        printf("9. Mostrar historial de un estudiante\n");
        printf("10. Top 3 libros más prestados\n");
        printf("11. Salir\n");
        printf("Selecciona una opcion: ");
        scanf("%d",&op);

        switch(op){

            case 1: 
            mostrarCatalogo(); 
            break;

            case 2: 
            registrarEstudiante();
            break;

            case 3:
            printf("ID estudiante: ");
            scanf("%d",&id);
            encolar(id,1);
            break;

            case 4:
            printf("ID estudiante: ");
            scanf("%d",&id);
            encolar(id,2);
            break;

            case 5: 
            atender(); 
            break;

            case 6: 
            agregarLibro(); 
            break;

            case 7: 
            popIncidencia(); 
            break;

            case 8:
            mostrarIncidencias();
            break;

            case 9:
            buscarYMostrarHistorial();
            break;

            case 10:
            top3();
            break;

            case 11:
            printf("\nSaliendo del sistema...");
            break;

            default:
            printf("\nOpcion invalida, por favor intente de nuevo.\n");

        }

    }while(op!=11);

    return 0;
}